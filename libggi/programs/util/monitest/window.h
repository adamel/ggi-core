/* 
 * universal window for ggi
 *
 * $Id$
 *
 *   Written in 1998 by Hartmut Niemann
 *   This software is placed in the public domain and can be used freely
 *   for any purpose. It comes without any kind of warranty, either
 *   expressed or implied, including, but not limited to the implied
 *   warranties of merchantability or fitness for a particular purpose.
 *   Use it at your own risk. the author is not responsible for any damage
 *   or consequences raised by use or inability to use this program.
 *
 */

#ifndef _WINDOW_H
#define _WINDOW_H

#include <ggi/ggi.h>
#include "ggicolors.h"

struct window {
	struct ggi_visual * vis ;           /* where to display */

	int xorigin;                 /* upper left corner */
	int yorigin;                 /* relative to visual */
	int xsize;                   /* graph width       */
	int ysize;                   

	ggi_color backgroundcolor;
	
	int borderwidth;             /* coloured border with # pixels */
	ggi_color bordercolor;

	char * title ;
	ggi_color titlecolor;
};

int default_window(struct window * w, struct ggi_visual * v);

int draw_window(struct window * w);


#endif



