/* $Id$
******************************************************************************

   Linux_kbd: input via linux MEDIUMRAW mode.

   Copyright (C) 1998-1999  Andrew Apted   [andrew@ggi-project.org]

   Permission is hereby granted, free of charge, to any person obtaining a
   copy of this software and associated documentation files (the "Software"),
   to deal in the Software without restriction, including without limitation
   the rights to use, copy, modify, merge, publish, distribute, sublicense,
   and/or sell copies of the Software, and to permit persons to whom the
   Software is furnished to do so, subject to the following conditions:

   The above copyright notice and this permission notice shall be included in
   all copies or substantial portions of the Software.

   THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
   IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
   FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL
   THE AUTHOR(S) BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
   IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
   CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

******************************************************************************
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <termios.h>

#include <signal.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/stat.h>

#include <linux/kd.h>
#include <linux/vt.h>
#include <linux/tty.h>
#include <linux/keyboard.h>

#include <ggi/internal/gii.h>
#include "linkey.h"

#undef DO_VTSWITCHING

typedef struct keyboard_hook
{
	int fd;
	int eof;

	int old_mode;
	struct termios old_termios;
	
	int modifiers;

	uint8  keydown_buf[128];
	uint32 keydown_sym[128];
	uint32 keydown_label[128];
	uint32 keydown_modifiers[128];

	int	call_vtswitch;
	int	needctrl2switch;
	int	ctrlstate;

#ifdef DO_VTSWITCHING
	gii_inputlinkbd_arg vthandling;
	int	vtnum;
	int 	vtfd;
	int	vt_switched_away;
	int	queue_expose_event;
#endif

} linkbd_priv;

#define LINKBD_PRIV(inp)	((linkbd_priv *) inp->priv)

#ifdef DO_VTSWITCHING
/*
******************************************************************************
 VT switch handling
******************************************************************************
*/

#ifdef SIGUNUSED
#define SWITCHSIG	SIGUNUSED
#else
/* Just a random signal which is rarely used */
#define SWITCHSIG	SIGXCPU
#endif

static gii_input *vtinput;


static inline void
setsig(int sig, void (*func)(int))
{
	struct sigaction sa;

	sa.sa_handler = func;
	sa.sa_flags = 0;
#ifdef SA_RESTART
	/* Restart syscalls if possible */
	sa.sa_flags |= SA_RESTART;
#endif
#ifdef SA_NOMASK
	/* Don't block the signal in our handler */
	sa.sa_flags |= SA_NOMASK;
#endif
	sigemptyset(&sa.sa_mask);
	sigaction(sig, &sa, NULL);
}


static inline void
send_expose_event(gii_input *inp)
{
	gii_event ev;

	ev.any.size   = sizeof(gii_expose_event);
	ev.any.type   = evExpose;
	ev.any.origin = GII_EV_ORIGIN_NONE;
	ev.any.target = GII_EV_TARGET_ALL;

	ev.expose.x = ev.expose.y = 0;
	ev.expose.w = LINKBD_PRIV(inp)->vthandling.x;
	ev.expose.h = LINKBD_PRIV(inp)->vthandling.y;

	giiEventSend(inp, &ev);

	GIIDPRINT_EVENTS("linux_kbd: EXPOSE sent.\n");
}


static void
switching_handler(int signo)
{
	volatile linkbd_priv *priv;
	sigset_t newset, oldset;
	
	/* Block all signals while executing handler */
	sigfillset(&newset);
	sigprocmask(SIG_BLOCK, &newset, &oldset);
	
	priv = LINKBD_PRIV(vtinput);
	
	if (priv->vt_switched_away) {
		GIIDPRINT_MISC("acquire_vt START\n");

		/* Acknowledge the VT */
		ioctl(priv->vtfd, VT_RELDISP, VT_ACKACQ);

		if (priv->vthandling.onconsole) {
			/* An expose event will be queued in
			   GII_keyboard_poll */
			priv->queue_expose_event = 1;
		}

		if (priv->vthandling.switchback) {
			priv->vthandling.switchback(priv->vthandling.funcarg);
		}

		priv->vt_switched_away = 0;

		GIIDPRINT_MISC("acquire_vt DONE\n");
	} else {
		GIIDPRINT_MISC("release_vt START\n");

		priv->vt_switched_away = 1;
	
		if (priv->vthandling.switchaway) {
			priv->vthandling.switchaway(priv->vthandling.funcarg);
		}

		/* Now release the VT */
		ioctl(priv->vtfd, VT_RELDISP, 1);

		if (priv->vthandling.dohalt) {
			/* Suspend program until we get switched back */
			GIIDPRINT_MISC("release_vt SUSPEND\n");

			sigprocmask(SIG_SETMASK, &oldset, NULL);
			while (priv->vt_switched_away) {
				/* Note: we rely on the acquire signal
				   interrupting us  */
				pause();
			}
		}
		GIIDPRINT_MISC("release_vt DONE\n");
	}

	sigprocmask(SIG_SETMASK, &oldset, NULL);
}


static int
vtswitch_open(gii_input *inp)
{
	linkbd_priv *priv = LINKBD_PRIV(inp);
	char filename[80];
	int query_fd;
	struct vt_stat vt_state;
	struct vt_mode qry_mode;

	/* Query free VT and current VT */
	query_fd = open("/dev/tty", O_RDWR);
	if (query_fd < 0) {
		perror("L/vtswitch: open /dev/tty");
		return -1;
	}

	if (ioctl(query_fd, VT_GETSTATE, &vt_state) != 0) {
		perror("L/vtswitch: VT_GETSTATE failed");
		fprintf(stderr, "L/vtswitch: (You need to be running "
			"directly on a virtual console).\n");
		close(query_fd);
		return -1;
	}
	priv->vtnum = vt_state.v_active;
	close(query_fd);

	/* open new VT */
	sprintf(filename, "/dev/tty%d", priv->vtnum);

	priv->vtfd = open(filename, O_RDWR | O_NDELAY);
	if (priv->vtfd < 0) {
		fprintf(stderr, "L/vtswitch: open %s: %s\n",
			filename, strerror(errno));
		priv->vtfd = -1;
		return -1;
	}
	GIIDPRINT_MISC("L/vtswitch: Using VT %d.\n", priv->vtnum);
	
	if (priv->vthandling.onconsole) {
		/* Disable normal text on the console */
		ioctl(priv->vtfd, KDSETMODE, KD_GRAPHICS);
	}
	
	/* Unfortunately, we need to take control over VT switching like
	 * Xfree and SVGAlib does.  Sigh.
	 */
	ioctl(priv->vtfd, VT_GETMODE, &qry_mode);

	qry_mode.mode = VT_PROCESS;
	qry_mode.relsig = SWITCHSIG;
	qry_mode.acqsig = SWITCHSIG;
	
	priv->vt_switched_away = 0;
	vtinput = inp;

	setsig(SWITCHSIG, switching_handler);

	if (ioctl(priv->vtfd, VT_SETMODE, &qry_mode) < 0) {
		perror("L/vtswitch: Setting VT mode failed");
		close(priv->vtfd);
		priv->vtfd = -1;
		return -1;
	}
	
	GIIDPRINT_MISC("L/vtswitch: open OK.\n");

	return 0;
}


static void
vtswitch_close(gii_input *inp)
{
	linkbd_priv *priv = LINKBD_PRIV(inp);
	struct vt_mode qry_mode;

	if (priv->vtfd >= 0) {
		if (priv->vthandling.onconsole) {
			ioctl(priv->vtfd, KDSETMODE, KD_TEXT);
		}
		if (ioctl(priv->vtfd, VT_GETMODE, &qry_mode) == 0) {
			qry_mode.mode = VT_AUTO;
			ioctl(priv->vtfd, VT_SETMODE, &qry_mode);
		}
		
		signal(SWITCHSIG, SIG_DFL);

		close(priv->vtfd);
		priv->vtfd = -1;
	}

	GIIDPRINT_MISC("L/vtswitch: close OK.\n");
}
#endif /* DO_VTSWITCHING */

/*
******************************************************************************
 Keyboard handling
******************************************************************************
*/

static int GII_keyboard_init(gii_input *inp, char *filename)
{
	int fd;
	struct termios new;
	linkbd_priv *priv;

	/* open the tty */
	fd = open(filename, O_RDWR);

	if (fd < 0) {
		perror("Linux-kbd: Couldn't open TTY");
		return GGI_ENODEVICE;;
	}

	/* allocate keyboard hook */
	if ((priv = malloc(sizeof(linkbd_priv))) == NULL) {
		close(fd);
		return GGI_ENOMEM;
	}

	/* put tty into "straight through" mode.
	 */
	if (tcgetattr(fd, &priv->old_termios) < 0) {
		perror("Linux-kbd: tcgetattr failed");
	}

	new = priv->old_termios;

	new.c_lflag &= ~(ICANON | ECHO  | ISIG);
	new.c_iflag &= ~(ISTRIP | IGNCR | ICRNL | INLCR | IXOFF | IXON);
	new.c_iflag |= IGNBRK;
	new.c_cc[VMIN]  = 0;
	new.c_cc[VTIME] = 0;

	if (tcsetattr(fd, TCSANOW, &new) < 0) {
		perror("Linux-kbd: tcsetattr failed");
	}

	/* Put the keyboard into MEDIUMRAW mode.  Despite the name, this
	 * is really "mostly raw", with the kernel just folding long
	 * scancode sequences (e.g. E0 XX) onto single keycodes.
	 */
	if (ioctl(fd, KDGKBMODE, &priv->old_mode) < 0) {
		perror("Linux-kbd: couldn't get mode");
		priv->old_mode = K_XLATE;
	}
	if (ioctl(fd, KDSKBMODE, K_MEDIUMRAW) < 0) {
		perror("Linux-kbd: couldn't set raw mode");
		tcsetattr(fd, TCSANOW, &(priv->old_termios));
		close(fd);
		free(priv);
		return GGI_ENODEVICE;
	}

	priv->fd = fd;
	priv->eof = 0;
	priv->call_vtswitch = 1;
	memset(priv->keydown_buf, 0, sizeof(priv->keydown_buf));

	if (getenv("GII_CTRLALT_VTSWITCH")) {
		priv->needctrl2switch = 1;
		priv->ctrlstate = 0;
	} else {
		priv->needctrl2switch = 0;
		priv->ctrlstate = 1;
	}
	inp->priv = priv;

	GIIDPRINT_MISC("Linux-kbd: init OK.\n");

	return 0;
}


static gii_event_mask GII_keyboard_flush_keys(gii_input *inp)
{
	linkbd_priv *priv = LINKBD_PRIV(inp);
	gii_event_mask rc = 0;
	gii_event ev;
	int code;

	for (code=0; code < 128; code++) {

		if (! priv->keydown_buf[code]) {
			continue;
		}
		priv->keydown_buf[code] = 0;

		/* Send a key-release event */

		_giiEventBlank(&ev);
		
		ev.any.type   = evKeyRelease;
		ev.any.size   = sizeof(gii_key_event);
		ev.any.origin = inp->origin;
		ev.any.target = GII_EV_TARGET_ALL;

		ev.key.button = code;
		ev.key.sym    = priv->keydown_sym[code];
		ev.key.label  = priv->keydown_label[code];
		ev.key.modifiers = priv->keydown_modifiers[code];

		GIIDPRINT_EVENTS("Linux-kbd: flushing key: button=0x%02x "
			"modifiers=0x%02x sym=0x%04x label=0x%04x.\n",
			ev.key.button, ev.key.modifiers, ev.key.sym, 
			ev.key.label);
		
		_giiEvQueueAdd(inp, &ev);

		rc |= (1 << ev.any.type);
	}

	priv->modifiers = 0;

	if (priv->needctrl2switch) {
		priv->ctrlstate = 0;
	}

	return rc;
}


static gii_event_mask GII_keyboard_handle_data(gii_input *inp)
{
	linkbd_priv *priv = LINKBD_PRIV(inp);
	gii_event ev;
	struct kbentry entry;
	unsigned char buf[32];
	int code;
	int read_len;
	int symval, labelval;

	_giiEventBlank(&ev);

	/* First get the keycode */

	read_len = read(priv->fd, buf, 1);
	if (read_len == 0) {
		/* End-of-file occured */
		priv->eof = 1;
		GIIDPRINT_EVENTS("Linux-kbd: EOF occured on fd: %d\n", priv->fd);
		return 0;
	} else if (read_len < 0) {
		/* Error, we try again next time */
		perror("Linux-kbd: Error reading keyboard");
		return 0;
	}

	code = buf[0];

	if (code & 0x80) {
		code &= 0x7f;
		ev.key.type = evKeyRelease;
		priv->keydown_buf[code] = 0;

	} else if (priv->keydown_buf[code] == 0) {
		ev.key.type = evKeyPress;
		priv->keydown_buf[code] = 1;

	} else {
		ev.key.type = evKeyRepeat;
	}
	ev.key.button = code;
	
	/* Look up the keysym without modifiers, which will give us
	 * the key label (more or less).
	 */
	entry.kb_table = 0;
	entry.kb_index = code;
	if (ioctl(priv->fd, KDGKBENT, &entry) < 0) {
		GIIDPRINT("Linux-kbd: ioctl(KDGKBENT) failed.\n");
		return 0;
	}
	labelval = entry.kb_value;

	/* Now look up the full keysym in the kernel's table */

	/* calculate kernel-like shift value */
	entry.kb_table =
		((priv->modifiers & GII_MOD_SHIFT) ? (1<<KG_SHIFT) : 0) |
		((priv->modifiers & GII_MOD_CTRL)  ? (1<<KG_CTRL)  : 0) |
		((priv->modifiers & GII_MOD_ALT)   ? (1<<KG_ALT)   : 0) |
		((priv->modifiers & GII_MOD_META)  ? (1<<KG_ALT)   : 0);

	entry.kb_index = code;
	if (ioctl(priv->fd, KDGKBENT, &entry) < 0) {
		GIIDPRINT("Linux-kbd: ioctl(KDGKBENT) failed.\n");
		return 0;
	}

	switch (entry.kb_value) {

		case K_HOLE:
			GIIDPRINT_EVENTS("Linux-kbd: NOSUCHKEY\n");
			break;

		case K_NOSUCHMAP:
			GIIDPRINT_EVENTS("Linux-kbd: NOSUCHMAP\n");
			entry.kb_value = K_HOLE;
			break;
	}
	symval = entry.kb_value;

	ev.key.modifiers = priv->modifiers;

	_gii_linkey_trans(labelval, symval, &ev.key);

	/* keep track of shift state */
	if (GII_KTYP(ev.key.label) == GII_KT_MOD) {
		int mask = 1 << (ev.key.label & GII_KM_MASK);
		
		if (ev.key.type == evKeyRelease) {
			priv->modifiers &= ~mask;
		} else {
			priv->modifiers |= mask;
		}
	}

	GIIDPRINT_EVENTS("KEY-%s button=0x%02x modifiers=0x%02x "
		"sym=0x%04x label=0x%04x\n",
		(ev.key.type == evKeyRelease) ? "UP" : 
		((ev.key.type == evKeyPress) ? "DN" : "RP"),
		ev.key.button, ev.key.modifiers, 
		ev.key.sym,  ev.key.label);

	if (ev.any.type == evKeyPress) {
		priv->keydown_sym[code]    = ev.key.sym;
		priv->keydown_label[code]  = ev.key.label;
		priv->keydown_modifiers[code] = ev.key.modifiers;
	}

	if (priv->call_vtswitch) {
		if (ev.key.label == GIIK_CtrlL && priv->needctrl2switch) {
			if (ev.key.type == evKeyRelease) {
				priv->ctrlstate = 0;
			} else if (ev.key.type == evKeyPress) {
				priv->ctrlstate = 1;
			}
		}
		/* Check for console switch.  Unfortunately, the kernel doesn't
		 * recognize KT_CONS when the keyboard is in RAW or MEDIUMRAW
		 * mode, so _we_ have to.  Sigh.
		 */
		if ((ev.key.type == evKeyPress) &&
		    (KTYP(entry.kb_value) == KT_CONS) && priv->ctrlstate) {

			int new_cons = 1+KVAL(entry.kb_value);

			GIIDPRINT_MISC("Switching to console %d.\n", new_cons);

			if (ioctl(priv->fd, VT_ACTIVATE, new_cons) < 0) {
				perror("ioctl(VT_ACTIVATE)");
			}

			/* Clear the keydown buffer, since we'll never
			 * know what keys the user pressed (or released)
			 * while they were away.
			 */
			return GII_keyboard_flush_keys(inp);
		}
	}

	/* finally queue the key event */
	ev.any.size   = sizeof(gii_key_event);
	ev.any.origin = inp->origin;
	ev.any.target = GII_EV_TARGET_ALL;

	_giiEvQueueAdd(inp, &ev);

	return (1 << ev.any.type);
}


static gii_event_mask GII_keyboard_poll(gii_input *inp)
{
	linkbd_priv *priv = LINKBD_PRIV(inp);
	gii_event_mask result = 0;

#ifdef DO_VTSWITCHING
	if (priv->queue_expose_event) {
		send_expose_event(inp);
		priv->queue_expose_event = 0;
	}
#endif

	if (priv->eof) {
		/* End-of-file, don't do any polling */
		return 0;
	}

	GIIDPRINT_EVENTS("linux_kbd: poll(%p)\n", inp);
	
	for (;;) {
		fd_set readset;
		struct timeval t = {0,0};
		int rc;

		FD_ZERO(&readset);
		FD_SET(priv->fd, &readset);

		rc = select(inp->maxfd, &readset, NULL, NULL, &t);

		if (rc <= 0) break;

		result |= GII_keyboard_handle_data(inp);
		
		if (priv->eof) break;
	}

	return result;
}


/* ---------------------------------------------------------------------- */


static gii_cmddata_getdevinfo lin_kbd_devinfo =
{
	"Linux Keyboard",		/* long device name */
	"lkbd",				/* shorthand */
	emKey | emExpose,		/* can_generate */
	128,				/* num_buttons */
	0				/* num_axes */
};

static int GII_lin_kbd_getdevinfo(gii_input *inp, gii_event *ev)
{
	gii_cmddata_getdevinfo *DI;

	_giiEventBlank(ev);
	
	ev->any.size   = sizeof(gii_cmd_nodata_event) +
		         sizeof(gii_cmddata_getdevinfo);
	ev->any.type   = evCommand;
	ev->any.origin = inp->origin;
	ev->cmd.code   = GII_CMDCODE_GETDEVINFO;

	DI = (gii_cmddata_getdevinfo *) &ev->cmd.data;

	*DI = lin_kbd_devinfo;
	
	return 0;
}


#ifdef DO_VTSWITCHING
static int GII_linkbd_sendevent(gii_input *inp, gii_event *ev)
{
	linkbd_priv *priv = LINKBD_PRIV(inp);	
	
	if (ev->any.type != evCommand) {
		return GGI_EEVUNKNOWN;
	}

	if (ev->cmd.code == GII_CMDCODE_LINKBDSETSIZE) {
		gii_linkbd_cmddata_setsize *data
			= (gii_linkbd_cmddata_setsize *) ev->cmd.data;
		priv->vthandling.x = data->x;
		priv->vthandling.y = data->y;
		
		return 0;
	}

	return GGI_EEVUNKNOWN;
}
#endif

/* ---------------------------------------------------------------------- */


static int GII_lin_kbd_close(gii_input *inp)
{
	linkbd_priv *priv = LINKBD_PRIV(inp);

	GIIDPRINT_MISC("Linux-kbd cleanup\n");

	if (priv == NULL) {
		/* Make sure we're only called once */
		return 0;
	}

#ifdef DO_VTSWITCHING
	if (priv->vtfd >= 0) {
		vtswitch_close(inp);
	}
#endif

	if (ioctl(priv->fd, KDSKBMODE, priv->old_mode) < 0) {
		perror("Linux-kbd: couldn't restore mode");
	}

	if (tcsetattr(priv->fd, TCSANOW, &priv->old_termios) < 0) {
		perror("Linux-kbd: tcsetattr failed");
	}

	close(priv->fd);

	free(priv);
	inp->priv = NULL;

	ggUnregisterCleanup((ggcleanup_func *)GII_lin_kbd_close, inp);

	fputc('\n', stderr);
	fflush(stderr);
	
	GIIDPRINT("Linux-kbd: exit OK.\n");

	return 0;
}

int GIIdlinit(gii_input *inp, const char *args, void *argptr)
{
	char *filename = "/dev/tty";
	gii_event ev;

	
	GIIDPRINT_MISC("linux_kbd starting.(args=\"%s\",argptr=%p)\n",
		    args, argptr);

	/* Initialize */
	if (args && *args) {
		filename = (char *) args;
	}

	if (GII_keyboard_init(inp, filename) < 0) {
		return -1;
	}

#ifdef DO_VTSWITCHING
	if (argptr) {
		LINKBD_PRIV(inp)->vthandling = *((gii_inputlinkbd_arg*)argptr);
		/* If this fails we just do without VT switching */
		vtswitch_open(inp);
	}
#endif
	
	/* Make sure the keyboard is reset when the app terminates */
	ggRegisterCleanup((ggcleanup_func *)GII_lin_kbd_close, inp);

#ifdef DO_VTSWITCHING
	inp->GIIsendevent = GII_linkbd_sendevent;
#endif
	inp->GIIeventpoll = GII_keyboard_poll;
	inp->GIIclose = GII_lin_kbd_close;

	inp->targetcan = emKey | emExpose;
	inp->GIIseteventmask(inp, emKey | emExpose);

	inp->maxfd = LINKBD_PRIV(inp)->fd + 1;
	FD_SET(LINKBD_PRIV(inp)->fd, &inp->fdset);

	/* Send initial cmdDevInfo event */
	GII_lin_kbd_getdevinfo(inp, &ev);
	_giiEvQueueAdd(inp, &ev);
	
	GIIDPRINT_MISC("linux_kbd fully up\n");

	return 0;
}
