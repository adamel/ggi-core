#ifndef _linmm_banked_h_
#define _linmm_banked_h_

/* 
 * ------------------------------------------------------------------------
 *
 *      Copyright (c) 1998 by Brian S. Julin <bri@forcade.calyx.com>
 *
 *	This program is free software; you can redistribute it and/or modify
 *	it under the terms of the GNU Library General Public License as 
 *	published by the Free Software Foundation; either version 2, or 
 *	(at your option) any later version.
 * 
 *	This program is distributed in the hope that it will be useful,
 *	but WITHOUT ANY WARRANTY; without even the implied warranty of
 *	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *	GNU Library General Public License for more details.
 *
 *	You should have received a copy of the GNU Library General Public 
 *	License	along with this program; see the file COPYING.LGPL .  
 *	If not, write to the Free Software Foundation, 675 Mass Ave, 
 *	Cambridge, MA 02139, USA.
 *
 * ------------------------------------------------------------------------
 */ 

extern unsigned char *__localafb;
extern unsigned char *__localdfb;
extern unsigned char *__localrfb;
extern unsigned char *__localwfb;

/* Later these get fed from visual.c or CHECKXY global variables */
#define BANKFB __localafb
#define RBANKFB __localrfb
#define LOGBYTPP 0

#endif /* _linmm_banked_h_ */



