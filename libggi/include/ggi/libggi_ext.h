#ifndef _LIBGGI_EXT_H_
#define _LIBGGI_EXT_H_

/*
 * (c) 1998 Andreas Beck becka@sunserver1.rz.uni-duesseldorf.de
 * ------------------------------------------------------------------------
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

#include <ggi/ggi.h>

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <ggi/libggi.h>

typedef int ggi_extid;	/* Don't rely on that ! */

ggi_extid    ggiExtensionRegister(char *name, int size,
			int (*paramchange)(ggi_visual_t,int whatchanged));
int          ggiExtensionUnregister(ggi_extid id);
int	     ggiExtensionAttach(ggi_visual_t vis,ggi_extid id);
int	     ggiExtensionDetach(ggi_visual_t vis,ggi_extid id);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* _LIBGGI_EXT_H_ */
