/* $Id$
***************************************************************************

   Convert Linux keysyms into libggi syms and labels

   Copyright (C) 1998  Andrew Apted  [andrew@ggi-project.org]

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
#include <ggi/internal/gii-dl.h>

uint32 _gii_linkey_labeltrans(int keysym, int shift);
uint32 _gii_linkey_symtrans(int keysym, int shift);

#ifdef WANT_TRANSLATE_SHIFT

#define SHIFT_MODS  ((1<<KG_SHIFT) | (1<<KG_SHIFTL) | (1<<KG_SHIFTR))
#define CTRL_MODS   ((1<<KG_CTRL)  | (1<<KG_CTRLL) | (1<<KG_CTRLR))
#define ALT_MODS    ((1<<KG_ALT)   | (1<<KG_ALTGR))

int _gii_linkey_shifttrans(int shift);

#endif
