/* $Id$
***************************************************************************

   Maps Linux keysyms into libggi syms and labels

   Copyright (C) 1998  Andrew Apted  <andrew.apted@ggi-project.org>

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

#include <linux/keyboard.h>

static uint32 translate_sym(uint32 sym)
{
	if ((KTYP(sym) == KT_LATIN) || (KTYP(sym) == KT_LETTER)) {
		return sym & 0xff;
	}

	/* Keys that we treat specially */

	switch (sym) {
		case K_ENTER: return GII_KV_Return;
		case K_CAPS:  return GII_KEY_CAPSLOCK;
	}

	return sym ^ 0xf000;   /* undo some Linux braindamage */
}

static uint32 translate_label(uint32 sym, int shift)
{
	return translate_sym(sym);
}

#ifndef DONTWANT_TRANSLATE_SHIFT
static int translate_shift(int shift)
{
	return shift;
}
#endif
