/* $Id$
******************************************************************************

   Input-tele: initialization

   Copyright (C) 2006 Christoph Egger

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

#include "config.h"

#include <stdlib.h>
#include <string.h>

#include <ggi/gg.h>
#include <ggi/gii-module.h>
#include <ggi/internal/gii_debug.h>
//#include <ggi/input/tele.h>

static const char* driver  = "input-tele";
static const char* version = "0.1.0";

static int
GII_tele_poll(struct gii_source *src)
{
	/* XXX Move polling code from display-tele */


	return GII_OP_DONE;
}

static void
GII_tele_close(struct gii_source *src)
{

	/* XXX Close input-tele properly here */

	DPRINT_MISC("input-tele: closed\n");
}

static struct gii_cmddata_devinfo devinfo =
{
	"Tele Input",				/* long device name */
	GII_VENDOR_GGI_PROJECT,
	GII_PRODUCT_GGI_PROJECT,
	emKey | emPtrAbsolute | emPtrButton,
	1,
	0,		/* all valuators */
	256,		/* buttons */
};

EXPORTFUNC
int
GIIdl_tele(struct gii_source *src,
	  const char *target,
	  const char *args,
	  void *argptr);

int
GIIdl_tele(struct gii_source *src,
	  const char *target,
	  const char *args,
	  void *argptr)
{

	DPRINT_LIBS("GIIdl_tele(%p, \"%s\", \"%s\", %p) called\n", src,
		    target,
		    args ? args : "",
		    argptr);

	src->module.name = driver;
	src->module.version = version;

#if 0
	/* allocate private stuff */
	if ((priv = malloc(sizeof(tele_priv))) == NULL)
		return GGI_ENOMEM;

	ifi ((priv->origin = giiAddDevice(src, &devinfo, NULL)) == 0) {
		free(priv);
		return GGI_ENOMEM;
	}

	src->priv = priv;
#endif
	src->ops.poll  = GII_tele_poll;
	src->ops.close = GII_tele_close;


	/* XXX Set nerve here */

	DPRINT_MISC("input-tele fully up\n");

	return 0;
}
