/* $Id$
******************************************************************************

   Graphics library for GGI.  Events for genkgi helper

   Copyright (C) 1999 Jon Taylor [taylorj@ggi-project.org

   Permission is hereby granted, free of charge, to any person obtaining a
   copy of this software and associated documentation files (the "Software"),
   to deal in the Software without restriction, including without limitation
   the rights to use, copy, modify, merge, publish, distribute, sublicense,
   and/or sell copies of the Software, and to permit persons to whom the
   Software is furnished to do so, subject to the following conditions:

   The above copyright notice and this permission notice shall be included in
   all copies or substantial portions of the Software.

   THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
   IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
   FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL
   THE AUTHOR(S) BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
   IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
   CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

******************************************************************************
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include <ggi/default/genkgi.h>

int GGI_genkgi_flush(ggi_visual *vis, int x, int y, int w, int h, int tryflag)
{
	struct genkgi_priv *priv = GENKGI_PRIV(vis);
	int junkval; // There must be a better way to do this

	priv->kgicommand_ptr += getpagesize(); 
	(kgiu32)(priv->kgicommand_ptr) &= 0xfffff000;
	junkval = *((int *)(priv->kgicommand_ptr));
	
	/* Check if we are now in the last page, and reset the
	 * FIFO if so.  We can't use the last page to send
	 * more commands, since there's no page after it that
	 * we can touch to fault in the last page's commands.
	 */
	if ((priv->kgicommand_ptr - priv->mapped_kgicommand)
	    >= (priv->kgicommand_buffersize - getpagesize()))
	{
		GGIDPRINT_DRAW("Hit end of FIFO, attempting remap");
		munmap(priv->mapped_kgicommand, priv->kgicommand_buffersize);
		GGIDPRINT_DRAW("Passed munmap");
		if ((priv->mapped_kgicommand = 
		     mmap(NULL, 
			  priv->kgicommand_buffersize, 
			  PROT_READ | PROT_WRITE,
			  MAP_SHARED,
			  priv->fd_kgicommand, 
			  0)) == MAP_FAILED)
		{
			ggiPanic("Failed to remap kgicommand!");
		}
		GGIDPRINT_DRAW("Passed mmap");
		priv->kgicommand_ptr = priv->mapped_kgicommand;
		GGIDPRINT_DRAW("Passed kgicommand_ptr reset");
	}
	return 0;
}
