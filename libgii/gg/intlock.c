/* $Id$
***************************************************************************

   LibGG - Mutex implementation using locks-on-int

   Copyright (C) 1998 Marcus Sundberg	[marcus@ggi-project.org]
   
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
#include <ggi/gg.h>
#include "plat.h"

#define SLEEP_TIME	1000 /* 1/1000 sec */

void *ggLockCreate(void) {
	int *ret;

	if ((ret = malloc(sizeof(int))) != NULL) {
		*ret = 0;
	}
	return (void *) ret;
}

int ggLockDestroy(void *lock) {
	int *lck = (int *)lock;

	if (*lck != 0) {
		return GGI_ELOCKBUSY;
	}
	free(lck);
	return 0;
}

int ggLock(void *lock) {
	int *lck = (int *)lock;

	while (++(*lck) != 1) {
		--(*lck);
		_gg_usleep(SLEEP_TIME);
	}
	return 0;
}

int ggUnlock(void *lock) {
	int *lck = (int *)lock;
	
	--(*lck);
	return 0;
}

int ggTryLock(void *lock) {
	int *lck = (int *)lock;

	if (++(*lck) != 1) {
		--(*lck);
		return GGI_ELOCKBUSY;
	}
	return 0;
}

#define _ggiLockInit(mutex) \
	do { \
		(mutex).i = _ggi_malloc(sizeof(int)); \
		*(mutex).i = 0; \
	} while (0)

#define _ggiLockDestroy(mutex) \
	do { \
		free((mutex).i); (mutex).i=NULL; \
	} while (0)

#define _ggiLock(mutex)	\
	while (++(*(mutex).i) != 1) { \
		 (*(mutex).i)--; _ggi_usleep(10000); \
	}

#define _ggiUnlock(mutex) \
	do { (*(mutex).i)--; } while (0)
