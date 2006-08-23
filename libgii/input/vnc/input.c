/* $Id$
******************************************************************************

   Input-vnc: initialization

   Copyright (C) 2006 Peter Rosin      [peda@lysator.liu.se]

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

#include "config.h"

#include <stdlib.h>
#ifdef HAVE_STRING_H
#include <string.h>
#endif
#ifdef HAVE_SYS_TIME_H
#include <sys/time.h>
#endif

#ifdef HAVE_UNISTD_H
#include <unistd.h>
#endif

#include <ggi/gg.h>
#include <ggi/gii-module.h>
#include <ggi/internal/gii_debug.h>
#include <ggi/input/vnc.h>

static const char* driver  = "input-vnc";
static const char* version = "0.1.0";

typedef struct vnc_hook
{
	int sfd;
	int cfd;

	gii_vnc_new_client *new_client;
	gii_vnc_client_data *client_data;
	void *usr_ctx;

	uint32_t origin;
	uint32_t server_nerve;
	uint32_t client_nerve;

	uint8_t buttons;
} vnc_priv;

#define VNC_PRIV(inp)  ((vnc_priv *) inp->priv)

static void
GII_vnc_add_cfd(void *arg, int cfd)
{
	struct gii_source *src = arg;
	vnc_priv *priv = VNC_PRIV(src);

	DPRINT("add_cfd(%d)\n", cfd);

	if (priv->cfd != -1)
		return;

	priv->cfd = cfd;
	giiSetNerveReadFD(src, &priv->client_nerve, cfd);
}

static void
GII_vnc_del_cfd(void *arg, int cfd)
{
	struct gii_source *src = arg;
	vnc_priv *priv = VNC_PRIV(src);

	DPRINT("del_cfd(%d)\n", cfd);

	if (priv->cfd == -1)
		return;

	priv->cfd = -1;
	giiCutNerve(src, &priv->client_nerve);
}

static void
GII_vnc_key(void *arg, int down, uint32_t key)
{
	struct gii_source *src = arg;
	vnc_priv *priv = VNC_PRIV(src);
	gii_event ev;
	
	giiEventBlank(&ev, sizeof(gii_key_event));

	ev.any.size      = sizeof(gii_key_event);
	ev.any.type      = down ? evKeyPress : evKeyRelease;
	ev.any.origin    = priv->origin;
	ev.key.modifiers = 0;
	ev.key.sym       = key;
	ev.key.label     = key;
	ev.key.button    = key;
	giiPostEvent(src, &ev);
}

static void
GII_vnc_pointer(void *arg, uint8_t mask, uint16_t x, uint16_t y)
{
	struct gii_source *src = arg;
	vnc_priv *priv = VNC_PRIV(src);
	gii_event ev;
	uint8_t same = ~(mask ^ priv->buttons);
	int btn;

	giiEventBlank(&ev, sizeof(gii_pmove_event));

	ev.any.size       = sizeof(gii_pmove_event);
	ev.any.type       = evPtrAbsolute;
	ev.any.origin     = priv->origin;
	ev.pmove.x        = x;
	ev.pmove.y        = y;
	giiPostEvent(src, &ev);

	for (btn = 0; btn < 8; ++btn) {
		if (same & (1 << btn))
			continue;

		giiEventBlank(&ev, sizeof(gii_pbutton_event));

		ev.any.size       = sizeof(gii_pbutton_event);
		ev.any.type       = (mask & (1 << btn)) ?
			evPtrButtonPress : evPtrButtonRelease;
		ev.any.origin     = priv->origin;
		ev.pbutton.button = btn + 1;
		giiPostEvent(src, &ev);
	}

	priv->buttons = mask;
}

static int
GII_vnc_poll(struct gii_source *src)
{
	vnc_priv *priv = VNC_PRIV(src);
	fd_set rfds;
	struct timeval tv;

	DPRINT("poll(%p)\n", src);

	if (priv->cfd == -1)
		goto server;

	FD_ZERO(&rfds);
	FD_SET(priv->cfd, &rfds);
	tv.tv_sec = tv.tv_usec = 0;
	if (select(priv->cfd + 1, &rfds, NULL, NULL, &tv) == 1) {
		priv->client_data(priv->usr_ctx, priv->cfd);
	}

server:
	if (priv->sfd == -1)
		goto out;

	FD_ZERO(&rfds);
	FD_SET(priv->sfd, &rfds);
	tv.tv_sec = tv.tv_usec = 0;
	if (select(priv->sfd + 1, &rfds, NULL, NULL, &tv) == 1)
		priv->new_client(priv->usr_ctx);

	DPRINT("poll(%p) exit\n", src);

out:
	return GGI_OK;
}

static void
GII_vnc_close(struct gii_source *src)
{
	vnc_priv *priv = VNC_PRIV(src);

	free(priv);
	
	DPRINT_MISC("input-vnc: closed\n");
}

static struct gii_cmddata_devinfo devinfo =
{
	"VNC Input",				/* long device name */
	GII_VENDOR_GGI_PROJECT,
	GII_PRODUCT_GGI_PROJECT,
	emKeyPress | emKeyRelease | emPtrRelative | emPtrButton,
	1,
	0,		/* all valuators */
	256,		/* buttons */
};

EXPORTFUNC
int
GIIdl_vnc(struct gii_source *src,
	  const char *target,
	  const char *args,
	  void *argptr);

int
GIIdl_vnc(struct gii_source *src,
	  const char *target,
	  const char *args,
	  void *argptr)
{
	vnc_priv *priv;
	gii_vnc_arg *vncarg = argptr;

	DPRINT_LIBS("GIIdl_vnc(%p, \"%s\", \"%s\", %p) called\n", src,
		    target,
		    args ? args : "",
		    argptr);

	src->module.name = driver;
	src->module.version = version;

	if (!vncarg)
		return GGI_EARGREQ;

	/* allocate private stuff */
	if ((priv = malloc(sizeof(vnc_priv))) == NULL)
		return GGI_ENOMEM;

	if((priv->origin = giiAddDevice(src, &devinfo, NULL)) == 0) {
		free(priv);
		return GGI_ENOMEM;
	}

	priv->sfd         = vncarg->sfd;
	priv->cfd         = -1;

	priv->new_client  = vncarg->new_client;
	priv->client_data = vncarg->client_data;
	priv->usr_ctx     = vncarg->usr_ctx;

	vncarg->add_cfd = GII_vnc_add_cfd;
	vncarg->del_cfd = GII_vnc_del_cfd;
	vncarg->key     = GII_vnc_key;
	vncarg->pointer = GII_vnc_pointer;
	vncarg->gii_ctx = src;

	src->priv = priv;

	src->ops.poll  = GII_vnc_poll;
	src->ops.close = GII_vnc_close;

	if (priv->sfd != -1)
		giiSetNerveReadFD(src, &priv->server_nerve, priv->sfd);

	DPRINT_MISC("input-vnc fully up\n");

	return 0;
}
