/* 
 *  Graphics library for GGI.
 * 
 *  MODULE SYNOPSIS conf.c :
 *  
 *  This module deals with debugging.
 *  It   does   not   export  user      functions.
 *  It   does   not   export  extension functions.
 *  It exports the following  internal  functions:
 *  * void _DPRINT(const char *file,int line, const char *form,...)
 * 
 *  Copyright (C) 1997 Todd Fries - toddf@acm.org
 *  Modifications for SGI architecture by Emmanuel Marty <core@ggi-project.org>
 * 
 *  If you do any modifications, I would like you to send diffs to me
 *  to allow for collecting a more and more complete set of drivers and
 *  to improve existing ones.
 * 
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Library General Public
 *  License as published by the Free Software Foundation; either
 *  version 2 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Library General Public License for more details.
 *
 *  You should have received a copy of the GNU Library General Public
 *  License along with this library; if not, write to the Free
 *  Software Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 * 
 * ----------------------------------------------------------------------
 */

#include <stdio.h>
#include <stdarg.h>

#include "debug.h"

/* Global variables */
int _ggiDebugState=0;

#if !defined(__GNUC__)

#if 0 /* These are unused AFAIK */

void PASSERT(int x, char *arg, ...) {
	va_list args;

	if (!_ggiDebugState) return;

	if (!x) {
		va_start(args, arg);

		fprintf (stderr, "assertion failed.");
		vfprintf (stderr, arg, args);
	}
}

void DEBUG0(char *arg, ...) {
	va_list args;

	if (!_ggiDebugState) return;

	va_start(args, arg);
	vfprintf (stderr, arg, args);
}

void DEBUG1(char *arg, ...) {
	va_list args;

	if (!_ggiDebugState) return;

	va_start(args, arg);
	vfprintf (stderr, arg, args);
}

void DEBUG2(char *arg, ...) {
	va_list args;

	if (!_ggiDebugState) return;

	va_start(args, arg);
	vfprintf (stderr, arg, args);
}

void DEBUG3(char *arg, ...) {
	va_list args;

	if (!_ggiDebugState) return;

	va_start(args, arg);
	vfprintf (stderr, arg, args);
}

void DEBUG4(char *arg, ...) {
	va_list args;

	if (!_ggiDebugState) return;

	va_start(args, arg);
	vfprintf (stderr, arg, args);
}

void NOTICE(char *arg, ...) {
	va_list args;

	if (!_ggiDebugState) return;

	va_start(args, arg);
	vfprintf (stderr, arg, args);
}

void ERROR (char *format, ...) {
	va_list args;

	va_start(args, format);

	fprintf (stderr, "error : ");
	vfprintf (stderr, format, args);
	fprintf (stderr, "\n");
}

void debug_printf (char *form, ...) {
	va_list args;

	va_start(args, form);
	vfprintf (stderr, form, args);
}

#endif /* 0 */

void DPRINT(const char *form, ...) {
	va_list args;

	if (_ggiDebugState>0) {
		va_start(args, form);
		vfprintf(stderr,form,args);
		va_end(args);
	}
}

#endif /* #ifndef __GNUC__ */

void _DPRINT(const char *file,int line, const char *form,...) {
	va_list args;

	if (_ggiDebugState>0) {
		va_start(args, form);
		fprintf(stderr,"%s:%i: ",file,line);
		vfprintf(stderr,form,args);
		va_end(args);
	}
}
