/* $Id$
***************************************************************************

   Display-trueemu : blit32

   Copyright (C) 1998 Andrew Apted    [andrew@ggi-project.org]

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

#include <stdio.h>
#include <stdlib.h>

#include <ggi/internal/ggi-dl.h>

#include "trueemu.h"


/**************************************************
 ***
 ***  Blit functions for 32 bit BGR0 source
 ***
 **************************************************/


#define R_OFF  2
#define G_OFF  1
#define B_OFF  0

#define SRC_STEP  4


#include "genblit.c"


TrueemuBlits _ggi_trueemu_blit32_table =
{
	_ggi_trueemu_blit_b32_d0,
	_ggi_trueemu_blit_b24_d0,

	_ggi_trueemu_blit_b16_d0,
	_ggi_trueemu_blit_b16_d2_ev,
	_ggi_trueemu_blit_b16_d2_od,
	_ggi_trueemu_blit_b16_d4_ev,
	_ggi_trueemu_blit_b16_d4_od,
	
	_ggi_trueemu_blit_b8_d0,
	_ggi_trueemu_blit_b8_d2_ev,
	_ggi_trueemu_blit_b8_d2_od,
	_ggi_trueemu_blit_b8_d4_ev,
	_ggi_trueemu_blit_b8_d4_od,
	
	_ggi_trueemu_blit_b4_d0,
	_ggi_trueemu_blit_b4_d2_ev,
	_ggi_trueemu_blit_b4_d2_od,
	_ggi_trueemu_blit_b4_d4_ev,
	_ggi_trueemu_blit_b4_d4_od,
};
