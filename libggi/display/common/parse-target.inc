/* $Id$
***************************************************************************

   Common target parsing code.

   Copyright (C) 1998  Andrew Apted     [andrew.apted@ggi-project.org]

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

/* ------------------------------------------------------------------------
 *
 *  _GGIparsetarget:
 *
 *	Parses a target descriptor out of a string, and returns a
 *	pointer to after the last character of the target.  Handles
 *	bracketized forms appropriately.  Returns NULL if an error
 *	occurs.
 *
 *	For example:
 *
 *              "display-multi:(display-KGI:/dev/head1):display-X\0"
 *                             ^                       ^
 *                             |__str                  |__result
 *
 *              target: "display-KGI:/dev/head1"
 *
 * ------------------------------------------------------------------------
 */

#include <stdio.h>
#include <ctype.h>

static char *_GGIparsetarget(char *str, char *target, int max)
{
	int bracketized=0;
	int bracket_count=0;

	while (*str && isspace((int)*str)) str++;

	if (*str == 0) {
		fprintf(stderr, "libggi: Missing target descriptor !\n");
		*target = 0;
		return NULL;
	}

	if (*str == '(') {
		bracketized=1;
		bracket_count++;
		str++;
	}

	while (*str) {
		if (*str == '(') {
			bracket_count++;
		
		} else if (*str == ')') {
		
			if (bracket_count == 0) {
				fprintf(stderr, "libggi: Bad target "
					"descriptor : unexpected ')'.\n");
				*target = 0;
				return NULL;
			}

			bracket_count--;

			if (bracketized && (bracket_count == 0)) {
				str++;
				break;
			}
		}

		if (max <= 2) {
			fprintf(stderr, "libggi: target descriptor "
				"too long.\n");
			*target = 0;
			return NULL;
		}
		
		*target++ = *str++; max--;
	}

	*target = 0;

	if (bracket_count > 0) {
		fprintf(stderr, "libggi: Bad target descriptor : "
			"missing ')'.\n");
		return NULL;
	}

	return str;
}
