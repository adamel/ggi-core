/* $Id$
******************************************************************************

   LibGG - Mutex implementation using win32 critical sections

   Copyright (C) 2004 Peter Ekberg	[peda@lysator.liu.se]
   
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

#include "plat.h"
#include <windows.h>
#include <ggi/internal/gg.h>

void *ggLockCreate(void)
{
	CRITICAL_SECTION *ret;

	ret = malloc(sizeof(CRITICAL_SECTION));
	if (ret == NULL)
		return NULL;

	InitializeCriticalSection(ret);
	return (void *) ret;
}

int ggLockDestroy(void *lock)
{
	/* If lock is locked, or NULL, it's better to crash hard than allow
	   a broken app continue to run. */
	DeleteCriticalSection((CRITICAL_SECTION *)lock);
	free(lock);
	return 0;
}
	
int ggLock(void *lock)
{
	EnterCriticalSection((CRITICAL_SECTION *)lock);
	return 0;
}

int ggUnlock(void *lock)
{
	LeaveCriticalSection((CRITICAL_SECTION *)lock);
	return 0;
}

int ggTryLock(void *lock)
{
	if (TryEnterCriticalSection((CRITICAL_SECTION *)lock))
		return 0;
	else
		return GGI_EBUSY;
}

int _ggInitLocks(void)
{
	return 0;
}

void _ggExitLocks(void)
{
	return;
}
