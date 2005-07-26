#include <ggi/errors.h>
#include <ggi/gii-module.h>
#include <ggi/internal/gii_debug.h>

giifunc_src_init input_null;

int
input_null(struct gii_source *src,
		const char *target,
		const char *args,
		void *argptr)
{
	DPRINT_MISC("input-null starting. (args=%s,argptr=%p)\n",args,argptr);

	src->driver  = "input-null";
	src->version = "1.0.0";
	
	DPRINT_MISC("input-null fully up\n");
	
	return GGI_OK;
}
