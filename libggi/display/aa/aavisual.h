/*
 * 	(c) 1997 Andreas Beck becka@sunserver1.rz.uni-duesseldorf.de
 *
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
 * 
*/

#ifndef _GGI_AAVISUAL_H
#define _GGI_AAVISUAL_H

#include <aalib.h>
#include "ggi-dl.h"

#define AA_PRIV(vis) ((struct AAhooks *)LIBGGI_PRIVATE(vis))

#define MANSYNC_CHILD
#define MANSYNC_ISASYNC ((AA_PRIV(vis))->isasync)

#ifdef MANSYNC_CHILD

typedef struct {
	ggi_visual	**visuals;
	int		nrvisuals;
	int		nrsync;
} mansync_hook;

/* This is defined in visual.c */
extern mansync_hook mansync_aa_hook_with_a_clashpreventing_name;

#define MANSYNC_CHILDPID ((AA_PRIV(vis))->syncpid)
#define MANSYNC_OLDHANDLER ((AA_PRIV(vis))->oldsynchandler)

#define MANSYNC_DOFLUSH { \
	if (mansync_aa_hook_with_a_clashpreventing_name.nrsync) { \
		int i = 0; \
		while (i < mansync_aa_hook_with_a_clashpreventing_name.nrvisuals) { \
			if (!AA_PRIV(mansync_aa_hook_with_a_clashpreventing_name.visuals[i])->isasync) { \
				_GGIdoflush(AA_PRIV(mansync_aa_hook_with_a_clashpreventing_name.visuals[i])); \
			} \
			i++; \
		} \
	} \
}
#elif defined(MANSYNC_PTHREAD)
#define MANSYNC_DOFLUSH _GGIdoflush(AA_PRIV(vis))
#else
#define MANSYNC_DOFLUSH #error NEED TO DEFINE MANSYNC_PTHREAD or MANSYNC_CHILD
#endif


struct AAhooks { 
	aa_context *context;
	aa_palette pal;
	int isasync;
#ifdef MANSYNC_CHILD
	int syncpid;
	void (*oldsynchandler) (int);
#endif
	int nocols;
	ggi_color *colormap;
};


#endif
