/* ------------------------------------------------------------------------
 *	blit32.c  -  part of the TrueEmu target of GGI.
 * ------------------------------------------------------------------------
 *
 * 	Copyright (c) 1998  Andrew Apted  <andrew.apted@ggi-project.org>
 *
 *	This library is free software; you can redistribute it and/or
 *	modify it under the terms of the GNU Library General Public
 *	License as published by the Free Software Foundation; either
 *	version 2, or (at your option) any later version.
 *
 *	You should have received a copy of the GNU Library General
 *	Public License along with this program; see the file
 *	COPYING.LGPL.  If not, write to the Free Software Foundation,
 *	Inc., 59 Temple Place - Suite 330, Boston, MA 02111-1307, USA
 *
 * ------------------------------------------------------------------------
 */

#include <stdio.h>
#include <stdlib.h>

#include "ggi-dl.h"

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


TrueemuBlits blit32_table =
{
	blit_b32_d0,
	blit_b24_d0,

	blit_b16_d0,
	blit_b16_d2_ev,
	blit_b16_d2_od,
	blit_b16_d4_ev,
	blit_b16_d4_od,
	
	blit_b8_d0,
	blit_b8_d2_ev,
	blit_b8_d2_od,
	blit_b8_d4_ev,
	blit_b8_d4_od,
	
	blit_b4_d0,
	blit_b4_d2_ev,
	blit_b4_d2_od,
	blit_b4_d4_ev,
	blit_b4_d4_od,
};
