/* ------------------------------------------------------------------------ 
 *	kbd.c  :  Display-FBDEV
 * ------------------------------------------------------------------------
 *
 *	Copyright (c) 1998  Andrew Apted  <andrew@ggi-project.org>
 *
 *	This library is free software; you can redistribute it and/or
 *	modify it under the terms of the GNU Library General Public
 *	License as published by the Free Software Foundation; either
 *	version 2, or (at your option) any later version.
 *
 *	You should have received a copy of the GNU Library General
 *	Public License along with this program; see the file
 *	COPYING.LGPL.  If not, write to the Free Software Foundation,
 *	Inc., 59 Temple Place - Suite 330, Boston, MA 02111-1307, USA
 *
 * ------------------------------------------------------------------------
 */

#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <fcntl.h>

#include <sys/time.h>
#include <sys/types.h>
#include <sys/ioctl.h>

#include <linux/kd.h>
#include <linux/vt.h>
#include <linux/keyboard.h>

#include "ggi-dl.h"
#include "fbdev.h"

extern int GGIevqueueadd(ggi_visual *vis, ggi_event *ev);  /* !!! */

static int translate_shift(int shift)
{
	return shift;
}

#include "../common/linux2ggi_keysym.inc"

/* ---------------------------------------------------------------------- */


void fbdev_init_keyboard(ggi_visual *vis)
{
	struct termios new;

	/* Put tty into "straight through" mode.  Note that the keyboard
	 * file-descriptor 'FBDEV_PRIV(vis)->kbd_fd' has already been opened
	 * for us by mode.c.
	 */

	tcgetattr(FBDEV_PRIV(vis)->kbd_fd, &(FBDEV_PRIV(vis)->kbd_termios));

	new = FBDEV_PRIV(vis)->kbd_termios;

	new.c_lflag &= ~(ICANON | ECHO | ISIG);
	new.c_iflag &= ~(ISTRIP | IGNCR | ICRNL | INLCR | IXOFF | IXON);
	new.c_cc[VMIN]  = 0;
	new.c_cc[VTIME] = 0;

	tcsetattr(FBDEV_PRIV(vis)->kbd_fd, TCSANOW, &new);

	/* Now set the tty into mediumraw mode.  Despite the name, this
	 * is really "mostly raw", with the kernel just taking care of
	 * folding long scancode sequences (e.g. E0 XX) onto single
	 * keycodes.
	 */

	if (ioctl(FBDEV_PRIV(vis)->kbd_fd, KDGKBMODE, &(FBDEV_PRIV(vis)->kbd_mode)) < 0) {
		DPRINT("display-fbdev: couldn't get keyboard mode.\n");
		FBDEV_PRIV(vis)->kbd_mode = K_XLATE;
	}

	ioctl(FBDEV_PRIV(vis)->kbd_fd, KDSKBMODE, K_MEDIUMRAW);
	
	memset(FBDEV_PRIV(vis)->keydown_buf, 0, sizeof(FBDEV_PRIV(vis)->keydown_buf));

	DPRINT("display-fbdev: kbd init OK.\n");
}


void fbdev_exit_keyboard(ggi_visual *vis)
{
	if (FBDEV_PRIV(vis)->kbd_fd >= 0) {
		ioctl(FBDEV_PRIV(vis)->kbd_fd, KDSKBMODE, FBDEV_PRIV(vis)->kbd_mode);
		tcsetattr(FBDEV_PRIV(vis)->kbd_fd, TCSANOW, &(FBDEV_PRIV(vis)->kbd_termios));
	}

	DPRINT("display-fbdev: kbd exit OK.\n");
}


void fbdev_handle_kbd_data(ggi_visual *vis)
{
	ggi_event kbd_event;

	struct kbentry entry;

	unsigned char buf[32];

	int code, shift;


	/* first get the keycode */

	if (read(FBDEV_PRIV(vis)->kbd_fd, buf, 1) < 1) {
		DPRINT("display-fbdev: Error reading keyboard.\n");
		return;
	}

	code = buf[0];

	if (code & 0x80) {
		code &= 0x7f;
		kbd_event.key.type = evKeyRelease;
		FBDEV_PRIV(vis)->keydown_buf[code] = 0;

	} else if (FBDEV_PRIV(vis)->keydown_buf[code] == 0) {
		kbd_event.key.type = evKeyPress;
		FBDEV_PRIV(vis)->keydown_buf[code] = 1;

	} else {
		kbd_event.key.type = evKeyRepeat;
	}

	kbd_event.key.code = code;
	
	
	/* Get the kernel's shift state.  This way is easier than
	 * keeping track of it ourselves.
	 */

	buf[0] = 6;

	if (ioctl(FBDEV_PRIV(vis)->kbd_fd, TIOCLINUX, buf) < 0) {
		DPRINT("display-fbdev: Couldn't read shift state.\n");
		entry.kb_table = 0;
	}

	shift = buf[0];

	kbd_event.key.effect = translate_shift(shift);
	kbd_event.key.normal = kbd_event.key.effect;
	kbd_event.key.locked = kbd_event.key.sticky = 0;
	

	/* Look up the keysym without modifiers, which will give us
	 * the key label (more or less).
	 */

	entry.kb_table = 0;
	entry.kb_index = code;
	
	if (ioctl(FBDEV_PRIV(vis)->kbd_fd, KDGKBENT, &entry) < 0) {
		DPRINT("display-fbdev: ioctl(KDGKBENT) failed.\n");
		return;
	}

	kbd_event.key.label = translate_label(entry.kb_value, shift);


	/* Now look up the full keysym in the kernel's table */

	entry.kb_table = shift;
	entry.kb_index = code;
	
	if (ioctl(FBDEV_PRIV(vis)->kbd_fd, KDGKBENT, &entry) < 0) {
		DPRINT("display-fbdev: ioctl(KDGKBENT) failed.\n");
		return;
	}

	switch (entry.kb_value) {
		case K_NOSUCHMAP: case K_HOLE:
			return;
	}

	kbd_event.key.sym = translate_sym(entry.kb_value);


	DPRINT("KEY%s code=0x%02x shift=0x%02x sym=0x%04x label=0x%04x\n",
		(kbd_event.key.type == evKeyRelease) ? "UP" : "DOWN",
		kbd_event.key.code, kbd_event.key.effect, 
		kbd_event.key.sym,  kbd_event.key.label);


	/* Check for console switch.  Unfortunately, the kernel doesn't
	 * recognize KT_CONS when the keyboard is in RAW or MEDIUMRAW
	 * mode, so *we* have to.  Sigh.
	 */
	
	if (KTYP(entry.kb_value) == KT_CONS) {

		int new_cons = 1+KVAL(entry.kb_value);

		DPRINT("Switching to console %d.\n", new_cons);
		
		if (ioctl(FBDEV_PRIV(vis)->kbd_fd, VT_ACTIVATE, new_cons) < 0) {
			  perror("ioctl(VT_ACTIVATE)");
		}
		
		/* No need to wait till it's active, the vt_process
		 * signal handler does that for us.
		 */
		 
		return;
	}
	

	/* finally queue the key event */

	kbd_event.key.size   = sizeof(ggi_key_event);
	kbd_event.key.origin = EV_ORIGIN_NONE;
	kbd_event.key.target = EV_TARGET_NONE;

	EV_TIMESTAMP(& kbd_event);

	GGIevqueueadd(vis, &kbd_event);
}
