/* $Id$
***************************************************************************

   Display-memory: headers

   Copyright (C) 1997 Andreas Beck      [becka@ggi-project.org]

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

#if defined(__CYGWIN32__) || defined (_AIX) || defined(__MINGW32__)
#define NO_SHM
#endif

#ifndef NO_SHM
#include <sys/ipc.h>
#include <sys/shm.h>
#endif

#include <ggi/internal/ggi-dl.h>

enum memtype { 
	MT_MALLOC, 		/* No parameters  : memory is malloced */
	MT_EXTERN, 		/* only a pointer : draw there. Take care it is big enough. */
	MT_SHMID, 		/* "shmid:%i"     : map shared memory at shmid */
	MT_SHMKEYFILE 		/* "keyfile:%c:%s": create and map shared mem corresponding to keyfile see ftok */
};

struct memhooks { 
	enum memtype memtype;
	void *memptr;
#ifndef NO_SHM
	int	shmid;
#endif
};

#define MEMLIB_PRIV(vis) ((struct memhooks *)LIBGGI_PRIVATE(vis))

extern int GGIresetmode(ggi_visual *vis);
