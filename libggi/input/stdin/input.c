/* $Id$
***************************************************************************

   Input-stdin: initialization

   Copyright (C) 1998 Andreas Beck      [becka@ggi-project.org]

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

#include <ggi/internal/gii.h>

#ifdef HAVE_UNISTD_H
#include <unistd.h>
#endif

struct queue {
	int haverelease;
	ggi_key_event key;
};

ggi_event_mask GII_stdin_poll(struct gii_input *inp,ggi_event_mask mask,
				struct timeval *t)
{
	fd_set readset;
	struct queue *queue=inp->priv;
	
	FD_ZERO(&readset);
	FD_SET(0,&readset);

	DPRINT_MISC("input-stdin: poll(%p,%08x,%d.%06ds);\n",
			inp,mask,t->tv_sec,t->tv_usec);
	
	if (mask & (emKeyPress | emKeyRelease))
	{
		if (queue->haverelease)
			return emKeyRelease;
		else if (select(1,&readset,NULL,NULL,t)>0)
			return (emKeyPress | emKeyRelease);
		else
			return 0;
	}
	else return 0;
}

int GII_stdin_read(struct gii_input *inp,ggi_event *ev,ggi_event_mask mask)
{
	unsigned char buf;
	struct queue *queue=inp->priv;

	if (queue->haverelease)
	{	ev->key=queue->key;
		ev->any.type=evKeyRelease;
		queue->haverelease=0;
		return 0;
	}
	/* FIXME keyev->time=;*/
	read(0,&buf,sizeof(buf));

	/* We just pretend to have a key for each sym ... */
	queue->key.sym =queue->key.label=
	queue->key.code=(uint32)buf;
	queue->haverelease=1;

	ev->key=queue->key;
	return 0;
}

int GII_stdin_close(gii_input *inp)
{
	free(inp->priv);
	
	DPRINT_MISC("input-stdin: close %p\n",inp);
	return 0;
}

int GGIdlinit(ggi_visual *vis,const char *args)
{
	gii_input *inp=(gii_input *)vis;	/* FIXME ! HACKHACKHACK !*/
	struct queue *queue;

	DPRINT_MISC("input-stdin starting.\n");

	if (NULL==(inp->priv=queue=malloc(sizeof(struct queue))))
	{
		DPRINT_MISC("input-stdin: no memory.\n");
		return GGI_DL_ERROR;
	}
	
	queue->haverelease=0;

	queue->key.size=sizeof(ggi_key_event);
	queue->key.type=evKeyPress;
	queue->key.origin=0x1234;	/*	FIXME	*/
	queue->key.target=0;
	queue->key.effect=queue->key.normal=
	queue->key.locked=queue->key.sticky=0;
	
	/* We leave these on the default handlers
	 *	inp->GIIseteventmask=_GIIstdseteventmask;
	 *	inp->GIIgeteventmask=_GIIstdgeteventmask;
	 *	inp->GIIgetselectfdset=_GIIstdgetselectfd;
	 */
	/* They are already set, so we can as well use them instead of
	 * accessing the curreventmask member directly.
	 */
	inp->GIIseteventmask(inp,emKeyPress | emKeyRelease);
	FD_SET(0,&(inp->fdset));	/* Add stdin */
	inp->maxfd=1;			/* Show it */

	inp->GIIclose	 =GII_stdin_close;
	inp->GIIeventpoll=GII_stdin_poll;
	inp->GIIeventread=GII_stdin_read;

	DPRINT_MISC("input-stdin fully up\n");

	return 0;
}

int GGIdlcleanup(ggi_visual *vis)
{
	DPRINT_MISC("dlcleanup called ... WHAT ?\n");
	return 0;
}

