/* $Id$
******************************************************************************

   LibGGI - fbdev mga2164w acceleration

   Copyright (C) 1999 Marcus Sundberg	[marcus@ggi-project.org]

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

#include "m2164w.h"


int GGIdlinit(ggi_visual *vis, const char *args, void *argptr)
{
	struct fbdev_hook  *fbdevpriv = FBDEV_PRIV(vis);
	struct m2164w_priv *priv;
	int fd = LIBGGI_FD(vis);
	
	priv = malloc(sizeof(struct m2164w_priv));
	if (priv == NULL) {
		return GGI_DL_ERROR;
	}

	fbdevpriv->mmioaddr = mmap(NULL, fbdevpriv->orig_fix.mmio_len,
				   PROT_READ | PROT_WRITE, MAP_SHARED,
				   fd, fbdevpriv->orig_fix.smem_len);
	if (fbdevpriv->mmioaddr == MAP_FAILED) {
		fprintf(stderr, "accel_flags: %d\n",
			fbdevpriv->var.accel_flags);
		perror("mmap");
		/* Can't mmap() MMIO region - bail out */
		fbdevpriv->mmioaddr = NULL;
		free(priv);
		return GGI_DL_ERROR;
	}

	GGIDPRINT_MISC("mga-2164w: Mapped MMIO region at %p\n",
		       fbdevpriv->mmioaddr);

	M2164W_PRIV(vis) = priv;
	
	vis->opdraw->drawhline = GGI_m2164w_drawhline;
	vis->opdraw->drawvline = GGI_m2164w_drawvline;
	vis->opdraw->drawline = GGI_m2164w_drawline;
	vis->opdraw->drawbox = GGI_m2164w_drawbox;
	vis->opdraw->copybox = GGI_m2164w_copybox;
//	vis->opdraw->fillscreen = GGI_m2164w_fillscreen;

	return GGI_DL_OPDRAW;
}


int GGIdlcleanup(ggi_visual *vis)
{
	struct fbdev_hook  *fbdevpriv = FBDEV_PRIV(vis);

	munmap(fbdevpriv->mmioaddr, fbdevpriv->orig_fix.mmio_len);

	GGIDPRINT_MISC("mga-2164w: Unmapped MMIO\n");
	
	free(M2164W_PRIV(vis));
	M2164W_PRIV(vis) = NULL;

	return 0;
}

#include <ggi/internal/ggidlinit.h>
