/* $Id$
***************************************************************************

   Display-memory: mode management

   Copyright (C) 1995 Andreas Beck      [becka@ggi-project.org]
   Copyright (C) 1997 Jason McMullan    [jmcc@ggi-project.org]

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
#include <string.h>

#include "memvisual.h"

int GGIdlinit(ggi_visual *vis,const char *args)
{
	LIBGGI_FD(vis)=-1;

	LIBGGI_GC(vis) = _ggi_malloc(sizeof(ggi_gc));

	DPRINT("display-memory coming up.\n");
	
	/* Allocate descriptor for screen memory */
	LIBGGI_PRIVATE(vis)=malloc(sizeof(struct memhooks));
	MEMLIB_PRIV(vis)->memtype=MT_MALLOC;	/* Default to mallocing. */

	if (args && *args)	/* We have parameters. Analyze them. */
	{
		DPRINT("display-memory has args.\n");
#ifdef HAVE_SHM
		if (strncmp(args,"shmid:",6)==0)
		{
			sscanf(args+6,"%i",&(MEMLIB_PRIV(vis)->shmid));
			DPRINT("display-memory has shmid-arg:%d.\n",
				MEMLIB_PRIV(vis)->shmid);
			MEMLIB_PRIV(vis)->memptr=shmat(MEMLIB_PRIV(vis)->shmid,NULL,0);
			DPRINT("display-memory: shmat at %p.\n",
				MEMLIB_PRIV(vis)->memptr);
			if (MEMLIB_PRIV(vis)->memptr!=(void *)-1) 
				MEMLIB_PRIV(vis)->memtype=MT_SHMID;
		}
		else if (strncmp(args,"keyfile:",8)==0)
		{
			int size;
			char id;
			char filename[1024];

			sscanf(args+8,"%d:%c:%s",&size,&id,filename);
			DPRINT("display-memory has keyfile-arg:%d:%c:%s.\n",
				size,id,filename);

			MEMLIB_PRIV(vis)->shmid=shmget(ftok(filename,id), size, IPC_CREAT|0666);
			DPRINT("display-memory has shmid:%d.\n",
				MEMLIB_PRIV(vis)->shmid);

			MEMLIB_PRIV(vis)->memptr=shmat(MEMLIB_PRIV(vis)->shmid,NULL,0);
			DPRINT("display-memory: shmat at %p.\n",
				MEMLIB_PRIV(vis)->memptr);
			if (MEMLIB_PRIV(vis)->memptr) 
				MEMLIB_PRIV(vis)->memtype=MT_SHMID;
		}
		else
#endif
		{
			/* Hack to work around a bug in gcc 2.8.1 */
			void *tmpptr = MEMLIB_PRIV(vis)->memptr;
			sscanf(args,"%p",&tmpptr);
			MEMLIB_PRIV(vis)->memptr = tmpptr;
			if (MEMLIB_PRIV(vis)->memptr)
				MEMLIB_PRIV(vis)->memtype=MT_EXTERN;
		}
	}

	vis->opdisplay->getmode=GGI_memory_getmode;
	vis->opdisplay->setmode=GGI_memory_setmode;
	vis->opdisplay->getapi=GGI_memory_getapi;
	vis->opdisplay->checkmode=GGI_memory_checkmode;
	vis->opdisplay->setflags=GGI_memory_setflags;
	
	return GGI_DL_OPDISPLAY;
}

int GGIdlcleanup(ggi_visual *vis)
{
	_GGI_memory_resetmode(vis);

	switch(MEMLIB_PRIV(vis)->memtype) {
	case MT_MALLOC:
	case MT_EXTERN:	/* Nothing to be done. */
	  	break;
#ifdef HAVE_SHM		
	case MT_SHMKEYFILE: /* FIXME ? Should we RMID the area ? */
	case MT_SHMID: 
	  	shmdt(MEMLIB_PRIV(vis)->memptr);
	  	break;
#endif	
	default:
		break;
	}

	free(LIBGGI_PRIVATE(vis));
	free(LIBGGI_GC(vis));

	return 0;
}

#include <ggi/internal/ggidlinit.h>
