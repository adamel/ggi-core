/* $Id$
***************************************************************************

   Mouse: input

   Copyright (C) 1998 Andrew Apted     [andrew@ggi-project.org]

   This library is free software; you can redistribute it and/or
   modify it under the terms of the GNU Library General Public
   License as published by the Free Software Foundation; either
   version 2 of the License, or (at your option) any later version.

   This library is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
   Library General Public License for more details.

   You should have received a copy of the GNU Library General Public
   License along with this library; if not, write to the Free
   Software Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.

***************************************************************************
*/

#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>

#include <sys/time.h>
#include <sys/types.h>
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <fcntl.h>

#include <ggi/internal/gii.h>

#ifdef HAVE_UNISTD_H
#include <unistd.h>
#endif

#ifdef __linux__  /* !!! Autoconf me */
#include <linux/kdev_t.h>   /* only needed for MAJOR() macro */
#include <linux/major.h>    /* only needed for MISC_MAJOR */
#endif

#define MAX_PROTNAME_LEN	255
#define MAX_MOUSE_NAMES		8


/* ---------------------------------------------------------------------- */


typedef struct {
	const char *names[MAX_MOUSE_NAMES];

	/* Serial parameters.  If the mouse is not a serial mouse
	 * (for example, a busmouse), then default_baud should be < 0.
	 */

	int default_baud;
	int cflag;  int iflag;
	int oflag;  int lflag;

	char *name;

} MouseType;

typedef struct {
	int fd;
	struct termios old_termios;
	MouseType *type;
} MouseHook;

#define L_MOUSE_HOOK(inp)  ((MouseHook *) inp->priv)


#define C_NORM	(CREAD | CLOCAL | HUPCL)
#define I_NORM	(IGNBRK)


/* ---------------------------------------------------------------------- */


static MouseType T_microsoft =
{
	{ "Microsoft", "ms", NULL, },
	B1200, C_NORM | CS7, I_NORM, 0, 0,
	"ms"
};

static MouseType T_mousesys =
{
	{ "MouseSystems", "msc", NULL, },
	B1200, C_NORM | CS8 | CSTOPB, I_NORM, 0, 0,
	"msc"
};

static MouseType T_logitech = 
{
	{ "Logitech", "logi", NULL, },
	B1200, C_NORM | CS8 | CSTOPB, I_NORM, 0, 0,
	"logi"
};

static MouseType T_mmseries =
{
	{ "MMSeries", "mm", NULL, },
	B1200, C_NORM | CS8 | PARENB | PARODD, I_NORM, 0, 0,
	"logi"
};
	
static MouseType T_sun =
{
	{ "sun", NULL, },
	B1200, C_NORM | CS8 | CSTOPB, I_NORM, 0, 0,
	"sun"
};

static MouseType T_busmouse =
{
	{ "BusMouse", "bm", NULL, },
	-1, 0, 0, 0, 0,
	"sun"
};

static MouseType T_mouseman =
{
	{  "MouseMan", "mman", NULL, },
	B1200, C_NORM | CS7, I_NORM, 0, 0,
	"mman"
};

static MouseType T_ps2 =
{
 	{ "PS/2", "ps2", NULL, },
	-1, 0, 0, 0, 0,
 	"ps2"
};

/* The Holy Table of Mouse Parsers
*/

static MouseType *mice_types[] =
{
	& T_microsoft, 
	& T_mousesys,
	& T_logitech,
	& T_sun,
	& T_mmseries,
	& T_mouseman,
	& T_busmouse,
	& T_ps2,
	
	NULL,
};

#define DEFAULT_MOUSE  0


/* ---------------------------------------------------------------------- */


static int find_mouse(char *name)
{
	int m, n;

	for (m=0; mice_types[m] != NULL; m++) {
		MouseType *mtype = mice_types[m];
		for (n=0; (n < MAX_MOUSE_NAMES) && 
			     (mtype->names[n] != NULL); n++) {
			if (strcasecmp(mtype->names[n], name) == 0) {
				return m;  /* found it */
			}
		}
	}

	fprintf(stderr, "Unknown mouse type '%s' -- using the default.\n", 
		name);

	return DEFAULT_MOUSE;
}

#if 0
static int find_baud(char *baudname)
{
	switch (atoi(baudname))
	{
		case 9600: return B9600;
		case 4800: return B4800;
		case 2400: return B2400;
		case 1200: return B1200;
	}

	fprintf(stderr, "Baud rate '%s' not supported\n", baudname);
	
	return B1200;  /* !!! */
}
#endif

static int do_mouse_open(gii_input *inp, char *filename,
			 int dtr, int rts, int baud)
{
	MouseHook *mhook = L_MOUSE_HOOK(inp);

	struct termios new;


	mhook->fd = open(filename, O_RDWR | O_NOCTTY);

	if (mhook->fd < 0) {
		DPRINT("linux_mouse: Failed to open '%s'.\n", filename);
		return GGI_ENODEVICE;
	}

	if (mhook->type->default_baud >= 0) {

		/* set up the termios state and baud rate */
	
		tcflush(mhook->fd, TCIOFLUSH);

		if (tcgetattr(mhook->fd, &mhook->old_termios) < 0) {
			DPRINT("tcgetattr failed.\n");
/*			close(mhook->fd);	*/
/*			return -1;		*/
		}

		new = mhook->old_termios;

		if (baud < 0) {
			baud = mhook->type->default_baud;
		}
		
		new.c_cflag = mhook->type->cflag | baud;
		new.c_iflag = mhook->type->iflag;
		new.c_oflag = mhook->type->oflag;
		new.c_lflag = mhook->type->lflag;
		new.c_cc[VMIN]  = 1;
		new.c_cc[VTIME] = 0;

		if (tcsetattr(mhook->fd, TCSANOW, &new) < 0) {
			DPRINT("tcsetattr failed.\n");
/*			close(mhook->fd);	*/
/*			return -1;		*/
		}

		/* set up RTS and DTR modem lines */

		if ((dtr >= 0) || (rts >= 0)) {

			unsigned int modem_lines;

			if (ioctl(mhook->fd, TIOCMGET, &modem_lines) == 0) {

				if (dtr == 0) modem_lines &= ~TIOCM_DTR;
				if (rts == 0) modem_lines &= ~TIOCM_RTS;

				if (dtr > 0) modem_lines |= TIOCM_DTR;
				if (rts > 0) modem_lines |= TIOCM_RTS;
				
				ioctl(mhook->fd, TIOCMSET, &modem_lines);
			}
		}
	}

	return 0;
}

/* !!! All this parsing stuff is probably best done with the
 * ggParseOption() code, with things like "-file=/dev/mouse",
 * "-type=microsoft", "-baud=9600", and that sort of thing...
 */
 
static char *parse_field(char *dst, int max, char *src)
{
	int len=1;   /* includes trailing NUL */

	for (; *src && (*src != ','); src++) {

		if (len < max) {
			*dst++ = *src;
			len++;
		}
	}

	*dst = 0;

	if (*src == ',') {
		src++;
	}
	return src;
}

static void parse_mouse_specifier(char *spec, char *protname,
				  char *devname, char *options)
{
	*protname = *devname = *options = '\0';

	/* LISP-haters should shut their eyes now :) */
	if (spec) {
		parse_field(options, 255,
			    parse_field(devname, 255,
					parse_field(protname, MAX_PROTNAME_LEN,
						    spec)));
	}

	/* supply defaults for missing bits */
	if (*devname == '\0') {
		strcpy(devname, "/dev/mouse");
	}

	if (*protname == '\0') {
		struct stat m_stat;

		/* Protocol hasn't been specified. So try statting the
		 * file to see if it is a char device with Major == 10.
		 * In this case, the protocol is most likely BusMouse.
		 */
		strcpy(protname, "ms");

#ifdef __linux__ /* FIXME */
		if ((stat(devname, &m_stat) == 0) &&
		    S_ISCHR(m_stat.st_mode) &&
		    (MAJOR(m_stat.st_rdev) == MISC_MAJOR)) {
			switch (MINOR(m_stat.st_rdev)) {
			case 1:
				strcpy(protname, "ps2");
				break;
			default:
				strcpy(protname, "bm");
				break;
			}
		}
#endif
	}
}

static char *parse_opt_int(char *opt, int *val)
{
	*val = 0;

	for (; *opt && isdigit(*opt); opt++) {
		*val = ((*val) * 10) + ((*opt) - '0');
	}

	return opt;
}

static void parse_options(char *opt, int *baud, int *dtr, int *rts)
{
	while (*opt) switch (*opt++) {

		case 'b': case 'B':    /* baud */
			opt = parse_opt_int(opt, baud);
			break;

		case 'd': case 'D':    /* dtr */
			opt = parse_opt_int(opt, dtr);
			break;

		case 'r': case 'R':    /* rts */
			opt = parse_opt_int(opt, rts);
			break;

		default:
			fprintf(stderr, "Unknown mouse option "
				"'%c' -- rest ignored.\n", *opt);
			return;
	}
}


/* ---------------------------------------------------------------------- */


static int GII_mouse_close(gii_input *inp)
{
	MouseHook *mhook = L_MOUSE_HOOK(inp);

	DPRINT_MISC("linux_mouse cleanup\n");
	
	if (tcsetattr(mhook->fd, TCSANOW, &mhook->old_termios) < 0) {
		DPRINT("tcsetattr failed.\n");
	}

	close(mhook->fd);
	free(mhook);

	DPRINT("linux_mouse: exit OK.\n");

	return 0;
}

int GIIdlinit(gii_input *inp, const char *args, void *argptr)
{
	MouseHook *mhook;
	char protname[MAX_PROTNAME_LEN+1];
	char devname[256];
	char options[256];
	char argstring[MAX_PROTNAME_LEN+1+128];
	int mindex, ret;
	int dtr=-1, rts=-1, baud=-1;

	gii_input *mouseinp;
	char *spec = "";
	
	DPRINT_MISC("linux_mouse starting.(args=\"%s\",argptr=%p)\n",args,argptr);

	/* Initialize */

	if (args && *args) {
		spec = (char *) args;
	}

	/* parse the mouse specifier */
	
	parse_mouse_specifier(spec, protname, devname, options);
	parse_options(options, &baud, &dtr, &rts);

	if (strcmp(protname, "none") == 0
	    || strlen(protname) > MAX_PROTNAME_LEN) {
		return GGI_ENODEVICE;
	}

	/* allocate mouse private structure */

	if ((mhook = inp->priv = malloc(sizeof(MouseHook))) == NULL) {
		return GGI_ENOMEM;
	}

 	/* open mouse */

	mindex = find_mouse(protname);

	mhook->type = mice_types[mindex];

	if ((ret = do_mouse_open(inp, devname, dtr, rts, baud)) < 0) {
		free(mhook);
		return ret;
	}

	inp->GIIeventpoll = NULL;
	inp->GIIclose = GII_mouse_close;

	inp->targetcan = 0;
	inp->curreventmask = 0;

	inp->maxfd = 0;
	FD_ZERO(&inp->fdset);

	/* protname length is (guaranteed to have been) checked above */
	sprintf(argstring, "input-mouse:%d,%s", mhook->fd, mhook->type->name);
	if ((mouseinp = giiOpen(argstring, NULL)) == NULL) {
		GII_mouse_close(inp);
		free(mhook);
		return GGI_ENODEVICE;
	}

	inp = giiJoinInputs(inp, mouseinp);

	DPRINT_MISC("linux_mouse fully up\n");

	return 0;
}

