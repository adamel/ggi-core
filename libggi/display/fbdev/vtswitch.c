/* ------------------------------------------------------------------------ 
 *	vtswitch.c  :  Display-FBDEV
 * ------------------------------------------------------------------------
 *
 *	Copyright (c) 1998  Andrew Apted  <andrew.apted@ggi-project.org>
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

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <dlfcn.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <signal.h>

#include <sys/ioctl.h>
#include <sys/mman.h>

#include <linux/vt.h>
#include <linux/kd.h>

#include "ggi-dl.h"


static int our_vt = -1;
static int vt_fd  = -1;   /* same as kbd_fd which is used elsewhere */

static int vt_need_redraw = 0;


/* Variables for the signal handlers of the horrible VT_PROCESS beasty
 */

static volatile int __vt_back;
static ggi_visual * __vt_vis;


extern void handle_switched_away(ggi_visual *vis);
extern void handle_switched_back(ggi_visual *vis);

extern int GGIevqueueadd(ggi_visual *vis, ggi_event *ev);  /* !!! */


#define SETSIG(sig, fun) \
{ \
	struct sigaction sa; \
\
	sa.sa_handler = fun; \
	sa.sa_flags = 0; \
	sigemptyset(&sa.sa_mask); \
	sigaction(sig, &sa, NULL); \
}


static void release_vt_handler(int n)
{
	SETSIG(SIGUSR1, release_vt_handler);

	__vt_back=0;

	DPRINT("release_vt_handler START\n");

	handle_switched_away(__vt_vis);

	/* now release the VT */

	ioctl(vt_fd, VT_RELDISP, 1);

	/* suspend program until we get switched back */
	
	DPRINT("release_vt_handler SUSPEND\n");

	while (! __vt_back) {    

		/* Note: we rely on the acquire signal interrupting us
		 */
		pause();
	}

	DPRINT("release_vt_handler DONE\n");
}


static void acquire_vt_handler(int n)
{
	SETSIG(SIGUSR2, acquire_vt_handler);

	DPRINT("acquire_vt_handler START\n");

	/* acknowledge the VT */

	ioctl(vt_fd, VT_RELDISP, VT_ACKACQ);

	handle_switched_back(__vt_vis);

	__vt_back=1;
	vt_need_redraw=1;

	DPRINT("acquire_vt_handler DONE\n");
}


int vtswitch_open(ggi_visual *vis)
{
	/* do the VT switching magic here */

	char filename[80];

	int qry_fd;
	struct vt_stat qry_stat;
	struct vt_mode qry_mode;


	/* query free VT and current VT */

	qry_fd = open("/dev/tty0", O_RDWR);

	if (qry_fd < 0) {
		perror("display-fbdev: open /dev/tty0");
		return -1;
	}

#if TRY_TO_USE_A_NEW_VIRTUAL_TERMINAL
	if (ioctl(qry_fd, VT_OPENQRY, &our_vt) != 0) {
		perror("display-fbdev: VT_OPENQRY failed");
		close(qry_fd);
		return -1;
	}
#endif
	
	if (ioctl(qry_fd, VT_GETSTATE, &qry_stat) != 0) {
		perror("display-fbdev: VT_GETSTATE failed");
		close(qry_fd);
		return -1;
	}
	
	our_vt = qry_stat.v_active;

	close(qry_fd);

#if TRY_TO_USE_A_NEW_VIRTUAL_TERMINAL
	DPRINT("display-fbdev: old VT=%d, new VT=%d\n", last_vt, our_vt);

	/* We jump through a few hoops here so when we open /dev/ttyN,
	 * it becomes our controlling terminal and we are allowed to
	 * call the VT_ACTIVATE ioctl on it.
	 */
	
	if (setpgid(0, getppid()) < 0) {
		perror("display-fbdev: setpgid failed");
	}

	if (setsid() < 0) {
		perror("display-fbdev: setsid failed");
	}
#endif


	/* open new VT */

	sprintf(filename, "/dev/tty%d", our_vt);

	vt_fd = open(filename, O_RDWR | O_NDELAY); if (vt_fd < 0) {
		fprintf(stderr, "display-fbdev: open %s: %s\n",
			filename, strerror(errno));
		return -1;
	}

	fprintf(stderr, "display-fbdev: Using VT %d.\n", our_vt);
	
	
#if TRY_TO_USE_A_NEW_VIRTUAL_TERMINAL
	if ((ioctl(vt_fd, VT_ACTIVATE,   our_vt) < 0) ||
	    (ioctl(vt_fd, VT_WAITACTIVE, our_vt) < 0)) {

		perror("display-fbdev: Activating VT failed");
		close(vt_fd);
		return -1;
	}
#endif

	/* Disable normal text on the console */

	ioctl(vt_fd, KDSETMODE, KD_GRAPHICS);
	

	/* Unfortunately, we need to take control over VT switching like
	 * Xfree and SVGAlib does.  Sigh.
	 */

	ioctl(vt_fd, VT_GETMODE, &qry_mode);

	qry_mode.mode = VT_PROCESS;
	qry_mode.relsig = SIGUSR1;
	qry_mode.acqsig = SIGUSR2;
	
	__vt_back = 1;
	__vt_vis  = vis;

	SETSIG(SIGUSR1, release_vt_handler);
	SETSIG(SIGUSR2, acquire_vt_handler);

	if (ioctl(vt_fd, VT_SETMODE, &qry_mode) < 0) {
		perror("display-fbdev: Setting VT mode failed");
		close(vt_fd);
		return -1;
	}


	LIBGGI_SELECT_FD(vis) = vt_fd;

	DPRINT("display-fbdev: vtswitch_open Success.\n");

	return vt_fd;
}


int vtswitch_close(ggi_visual *vis)
{
	struct vt_mode qry_mode;
	

	/* handle VT */

	ioctl(vt_fd, KDSETMODE, KD_TEXT);

	if (ioctl(vt_fd, VT_GETMODE, &qry_mode) == 0) {
		qry_mode.mode = VT_AUTO;
		ioctl(vt_fd, VT_SETMODE, &qry_mode);
	}
	
	signal(SIGUSR1, SIG_DFL);
	signal(SIGUSR2, SIG_DFL);

#if TRY_TO_USE_A_NEW_VIRTUAL_TERMINAL
	ioctl(vt_fd, VT_ACTIVATE,   last_vt);
	ioctl(vt_fd, VT_WAITACTIVE, last_vt);
#endif

	close(vt_fd);
		

	LIBGGI_SELECT_FD(vis) = -1;
	LIBGGI_FB_LINEAR(vis) = NULL;

	DPRINT("display-fbdev: vtswitch_close Success.\n");

	return 0;
}


void fbdev_handle_switch_data(ggi_visual *vis)
{
	ggi_event ev;


	if (! vt_need_redraw) {
		return;
	}

	vt_need_redraw=0;


	/* queue the expose event */

	ev.any.size   = sizeof(ggi_expose_event);
	ev.any.type   = evExpose;
	ev.any.origin = EV_ORIGIN_NONE;
	ev.any.target = EV_TARGET_NONE;

	EV_TIMESTAMP(& ev);

	ev.expose.x = ev.expose.y = 0;
	ev.expose.w = ev.expose.h = 0;   /* i.e. the whole screen */

	GGIevqueueadd(vis, &ev);

	DPRINT("display-fbdev: EXPOSE sent.\n");
}
