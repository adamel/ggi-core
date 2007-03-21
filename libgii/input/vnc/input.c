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
#include <ctype.h>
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
#include <ggi/gii-keyboard.h>
#include <ggi/internal/gii_debug.h>
#include <ggi/input/vnc.h>


typedef struct client_t {
	GG_LIST_ENTRY(client_t) others;
	void *ctx;
	int fd;
	int wfd;
	uint32_t nerve;
	uint32_t wnerve;
} vnc_client;

typedef struct vnc_hook
{
	int sfd;
	GG_LIST_HEAD(clients, client_t) clients;

	gii_vnc_new_client *new_client;
	gii_vnc_client_data *client_data;
	gii_vnc_write_client *write_client;
	void *usr_ctx;

	uint32_t origin;
	uint32_t server_nerve;

	uint8_t buttons;
} vnc_priv;

#define VNC_PRIV(inp)  ((vnc_priv *) inp->priv)
#define client_FOREACH(client, priv) \
	GG_LIST_FOREACH(client, &(priv)->clients, others)
#define client_FIRST(priv) \
	GG_LIST_FIRST(&(priv)->clients)
#define client_NEXT(client) \
	GG_LIST_NEXT(client, others)
#define client_INSERT(priv, client) \
	GG_LIST_INSERT_HEAD(&(priv)->clients, client, others)
#define client_REMOVE(client) \
	GG_LIST_REMOVE(client, others)

static void
GII_vnc_add_cfd(void *arg, void *ctx, int fd)
{
	struct gii_source *src = arg;
	vnc_priv *priv = VNC_PRIV(src);
	vnc_client *client;

	DPRINT("add_cfd(%d)\n", fd);

	client = malloc(sizeof(*client));
	client->ctx = ctx;
	client->fd = fd;
	client->wnerve = 0;
	client_INSERT(priv, client);
	giiSetNerveReadFD(src, &client->nerve, fd);
}

static void
GII_vnc_del_cfd(void *arg, void *ctx, int fd)
{
	struct gii_source *src = arg;
	vnc_priv *priv = VNC_PRIV(src);
	vnc_client *client;

	DPRINT("del_cfd(%d)\n", fd);

	client_FOREACH(client, priv) {
		if (client->ctx == ctx)
			break;
	}
	if (!client)
		return;

	giiCutNerve(src, &client->nerve);
	giiCutNerve(src, &client->wnerve);
	client_REMOVE(client);
	free(client);
}

static void
GII_vnc_add_cwfd(void *arg, void *ctx, int fd)
{
	struct gii_source *src = arg;
	vnc_priv *priv = VNC_PRIV(src);
	vnc_client *client;

	DPRINT("add_cwfd(%d)\n", fd);

	client_FOREACH(client, priv) {
		if (client->ctx == ctx)
			break;
	}
	if (!client)
		return;

	client->wfd = fd;
	giiSetNerveFD(src, &client->wnerve, fd, GII_NERVE_FD_WRITE);
}

static void
GII_vnc_del_cwfd(void *arg, void *ctx, int fd)
{
	struct gii_source *src = arg;
	vnc_priv *priv = VNC_PRIV(src);
	vnc_client *client;

	DPRINT("del_cwfd(%d)\n", fd);

	client_FOREACH(client, priv) {
		if (client->ctx == ctx)
			break;
	}
	if (!client)
		return;

	giiCutNerve(src, &client->wnerve);
	client->wnerve = 0;
}

static uint32_t map_key(uint32_t key)
{
	switch (key) {
	case 0xff08:   key = GIIUC_BackSpace;                          break;
	case 0xff09:   key = GIIUC_Tab;                                break;
	case 0xff0d:   key = GIIUC_Return;                             break;
	case 0xff1b:   key = GIIUC_Escape;                             break;
	case 0xff63:   key = GIIK_Insert;                              break;
	case 0xffff:   key = GIIUC_Delete;                             break;
	case 0xff50:   key = GIIK_Home;                                break;
	case 0xff57:   key = GIIK_End;                                 break;
	case 0xff55:   key = GIIK_PageUp;                              break;
	case 0xff56:   key = GIIK_PageDown;                            break;
	case 0xff51:   key = GIIK_Left;                                break;
	case 0xff52:   key = GIIK_Up;                                  break;
	case 0xff53:   key = GIIK_Right;                               break;
	case 0xff54:   key = GIIK_Down;                                break;
	case 0xffbe:   key = GIIK_F1;                                  break;
	case 0xffbf:   key = GIIK_F2;                                  break;
	case 0xffc0:   key = GIIK_F3;                                  break;
	case 0xffc1:   key = GIIK_F4;                                  break;
	case 0xffc2:   key = GIIK_F5;                                  break;
	case 0xffc3:   key = GIIK_F6;                                  break;
	case 0xffc4:   key = GIIK_F7;                                  break;
	case 0xffc5:   key = GIIK_F8;                                  break;
	case 0xffc6:   key = GIIK_F9;                                  break;
	case 0xffc7:   key = GIIK_F10;                                 break;
	case 0xffc8:   key = GIIK_F11;                                 break;
	case 0xffc9:   key = GIIK_F12;                                 break;
	case 0xffe1:   key = GIIK_ShiftL;                              break;
	case 0xffe2:   key = GIIK_ShiftR;                              break;
	case 0xffe3:   key = GIIK_CtrlL;                               break;
	case 0xffe4:   key = GIIK_CtrlR;                               break;
	case 0xffe7:   key = GIIK_MetaL;                               break;
	case 0xffe8:   key = GIIK_MetaR;                               break;
	case 0xffe9:   key = GIIK_AltL;                                break;
	case 0xffea:   key = GIIK_AltR;                                break;
	}

	return key;
}

static void
GII_vnc_key(void *arg, int down, uint32_t key)
{
	struct gii_source *src = arg;
	vnc_priv *priv = VNC_PRIV(src);
	gii_event ev;
	uint32_t remapped_key = map_key(key);
	
	giiEventBlank(&ev, sizeof(gii_key_event));

	ev.any.size      = sizeof(gii_key_event);
	ev.any.type      = down ? evKeyPress : evKeyRelease;
	ev.any.origin    = priv->origin;
	ev.key.modifiers = 0;
	ev.key.sym       = remapped_key;
	ev.key.label     = toupper(remapped_key);
	ev.key.button    = remapped_key;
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

	if (mask & ~same & (3 << 3)) {
		giiEventBlank(&ev, sizeof(gii_pmove_event));
		ev.any.size       = sizeof(gii_pmove_event);
		ev.any.type       = evPtrRelative;
		ev.any.origin     = priv->origin;
		if (mask & ~same & (1 << 3))
			ev.pmove.wheel += 120;
		if (mask & ~same & (1 << 4))
			ev.pmove.wheel -= 120;
		giiPostEvent(src, &ev);
	}

	for (btn = 0; btn < 8; ++btn) {
		if (btn == 3 || btn == 4) /* wheel emulation */
			continue;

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
	vnc_client *client;

	DPRINT("poll(%p)\n", src);

	/* Be very careful when iterating over the clients.
	 * Calling write_client and client_data might remove
	 * this client and/or other clients from the list.
	 * When the current client has been removed, there
	 * is no record of if the next client has also been
	 * removed. So, be defensive and restart the whole
	 * iteration when the current client has been closed.
	 * Zero out nerves as we go along, so that an active
	 * nerve is only handled once when this happens.
	 */
	client = client_FIRST(priv);
	while (client) {
		if (client->wnerve) {
			client->wnerve = 0;
			if (priv->write_client(client->ctx, client->wfd)) {
				/* client has been closed, don't touch */
				client = client_FIRST(priv);
				continue;
			}
		}
		if (client->nerve) {
			client->nerve = 0;
			if (priv->client_data(client->ctx, client->fd)) {
				/* client has been closed, don't touch */
				client = client_FIRST(priv);
				continue;
			}
		}
		client = client_NEXT(client);
	}

	if (priv->sfd != -1 && priv->server_nerve)
		priv->new_client(priv->usr_ctx);

	DPRINT("poll(%p) exit\n", src);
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
	emKeyPress | emKeyRelease | emPointer,
	1,
	0,		/* all valuators */
	256,		/* buttons */
};


static int
GII_vnc_init(struct gii_source *src,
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

	if (!vncarg)
		return GGI_EARGREQ;

	/* allocate private stuff */
	if ((priv = malloc(sizeof(vnc_priv))) == NULL)
		return GGI_ENOMEM;

	if((priv->origin = giiAddDevice(src, &devinfo, NULL)) == 0) {
		free(priv);
		return GGI_ENOMEM;
	}

	priv->sfd          = vncarg->sfd;
	GG_LIST_INIT(&priv->clients);

	priv->new_client   = vncarg->new_client;
	priv->client_data  = vncarg->client_data;
	priv->write_client = vncarg->write_client;
	priv->usr_ctx      = vncarg->usr_ctx;

	vncarg->add_cfd  = GII_vnc_add_cfd;
	vncarg->del_cfd  = GII_vnc_del_cfd;
	vncarg->add_cwfd = GII_vnc_add_cwfd;
	vncarg->del_cwfd = GII_vnc_del_cwfd;
	vncarg->key      = GII_vnc_key;
	vncarg->pointer  = GII_vnc_pointer;
	vncarg->gii_ctx  = src;

	src->priv = priv;

	src->ops.poll  = GII_vnc_poll;
	src->ops.close = GII_vnc_close;

	if (priv->sfd != -1)
		giiSetNerveReadFD(src, &priv->server_nerve, priv->sfd);

	DPRINT_MISC("input-vnc fully up\n");

	return 0;
}


struct gii_module_source GII_vnc = {
	GG_MODULE_INIT("input-vnc", 0, 1, GII_MODULE_SOURCE),
	GII_vnc_init
};

static struct gii_module_source *_GIIdl_vnc[] = {
	&GII_vnc,
	NULL
};

EXPORTFUNC
int GIIdl_vnc(int item, void **itemptr);
int GIIdl_vnc(int item, void **itemptr) {
	struct gii_module_source ***modulesptr;
	switch(item) {
	case GG_DLENTRY_MODULES:
		modulesptr = (struct gii_module_source ***)itemptr;
		*modulesptr = _GIIdl_vnc;
		return GGI_OK;
	default:
		*itemptr = NULL;
	}
	return GGI_ENOTFOUND;
}
