/* $Id$
******************************************************************************

   LibGG - Mutex implementation using locks-on-int

   Copyright (C) 1998 Marcus Sundberg	[marcus@ggi-project.org]
   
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

int ggInitLocks(void) {
	return 0;
}

void ggExitLocks(void) {
	return;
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

ggInitLocks
