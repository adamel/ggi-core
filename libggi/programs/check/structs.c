/* $Id$
******************************************************************************

   This is a GGI test application.

   Copyright (C) 1998 Andreas Beck	[becka@ggi-project.org]
  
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

#include <ggi/ggi.h>


static ggi_visual_t visual;
static ggi_pixel    white_pixel;


/**********************************************************************/

/* Leftover. Up to now, we have only one struct test, but we might want
 * to revive that ...
 */
struct test 
{	char *name;
	void (*func)(void);
	int active;
} tests[]=
{	
	{ NULL,NULL,0 }
};

/* Display usage info.
 */
void
usage(const char *prog)
{
	fprintf(stderr,"Usage:\n\n"
		       "%s [-flags] [--tests]\n\n"
		       "Supported flags are :\n",prog);

	fprintf(stderr,	"-? list available tests\n");

	exit(1);
}

/* Display usage info. List available tests.
 */
void
list_tests(void)
{
	int testnum;
	
	fprintf(stderr,"Available tests are :\n");
	
	for (testnum=0;tests[testnum].name;testnum++)
	{
		fprintf(stderr,"--%s\n",tests[testnum].name);
	}
}

/* Check arguments.
 */
int
parse_args(int argc,char **argv)
{
	int x,testnum;

	for (x=1;x<argc;x++) {
		if (*argv[x]=='-') {
			switch(argv[x][1]) {

				case '?': list_tests();return 1;
				case '-':
					for (testnum=0;tests[testnum].name;
					     testnum++) {
						if (strcmp(tests[testnum].name,
							   argv[x]+2)==0 ||
						    strcmp("all", argv[x]+2)
						    ==0) {
							tests[testnum].active=1;
						}
					}
					break;
				default:
					fprintf(stderr,
						"%s: Unknown switch '%s' !\n\n",
						argv[0],argv[x]);
					usage(argv[0]);
					return 1;
			}
		}
		else {
			fprintf(stderr,"%s: Can't parse '%s'.\n\n",argv[0],argv[x]);
			usage(argv[0]);
			return 1;
		}
	}	

	return 0;
}

/* Set the default mode and do all the work. We might want to split 
 * that later ...
 */
int
setup_mode(void)
{
	int err, i, j;
	ggi_color map[256];
	const ggi_directbuffer *buf;
	const ggi_pixelformat *pixfmt;
	ggi_mode gmode;

	if ((visual=ggiOpen(NULL)) == NULL) {
		fprintf(stderr,
			"unable to open default visual, exiting.\n");
		exit(1);
	}

	if ((err = ggiSetSimpleMode(visual, GGI_AUTO, GGI_AUTO,
				    GGI_AUTO, GT_AUTO)) == 0) {
		ggiGetMode(visual, &gmode);
		printf("Graph mode %dx%d (%dx%d virt)\n",
		       gmode.visible.x, gmode.visible.y,
		       gmode.virt.x, gmode.virt.y);
	} else {
		fprintf(stderr,"Can't set mode\n");
		return 1;
	}

	map[0].r=0xFFFF;
	map[0].g=0xFFFF;
	map[0].b=0xFFFF;
	white_pixel=ggiMapColor(visual, &map[0]);
	printf("white=%d\n",white_pixel);

	pixfmt = ggiGetPixelFormat(visual);

	printf("Pixel format: depth=%d, size=%d\n"
		"red_mask=%x, green_mask=%x, blue_mask=%x, alpha_mask=%x\n"
		"clut_mask=%x, fg_mask=%x, bg_mask=%x, texture_mask=%x\n\n",
		pixfmt->depth, pixfmt->size, 
		pixfmt->red_mask, pixfmt->green_mask, pixfmt->blue_mask, pixfmt->alpha_mask,
		pixfmt->clut_mask, pixfmt->fg_mask, pixfmt->bg_mask, pixfmt->texture_mask);

	for (i = 0; ; i++) {
		buf = ggiDBGetBuffer(visual, i);
		
		if (buf==NULL)
			break;
		printf("Direct buffer (frame #%d):\n", buf->frame);
		printf("Mapped at read:%p, write:%p (paged %d)\n",
		buf->read, buf->write, buf->page_size);
		switch(buf->layout)
		{
			case blPixelLinearBuffer: 
				printf("Layout: Linear Pixel Buffer\n");
				printf("Stride=%d\n", buf->buffer.plb.stride);
				printf("Pixelformat: (%d/%d bits) flags=%x stdform=%x\n",
					buf->buffer.plb.pixelformat->depth,
					buf->buffer.plb.pixelformat->size,
					buf->buffer.plb.pixelformat->flags,
					buf->buffer.plb.pixelformat->stdformat);
				printf("Mask red   : %8x Shift:%2d\n",
					buf->buffer.plb.pixelformat->red_mask,
					buf->buffer.plb.pixelformat->red_shift);
				printf("Mask green : %8x Shift:%2d\n",
					buf->buffer.plb.pixelformat->green_mask,
					buf->buffer.plb.pixelformat->green_shift);
				printf("Mask blue  : %8x Shift:%2d\n",
					buf->buffer.plb.pixelformat->blue_mask,
					buf->buffer.plb.pixelformat->blue_shift);
				printf("Mask alpha : %8x Shift:%2d\n",
					buf->buffer.plb.pixelformat->alpha_mask,
					buf->buffer.plb.pixelformat->alpha_shift);
				printf("Mask clut  : %8x Shift:%2d\n",
					buf->buffer.plb.pixelformat->clut_mask,
					buf->buffer.plb.pixelformat->clut_shift);
				printf("Mask fg    : %8x Shift:%2d\n",
					buf->buffer.plb.pixelformat->fg_mask,
					buf->buffer.plb.pixelformat->fg_shift);
				printf("Mask bg    : %8x Shift:%2d\n",
					buf->buffer.plb.pixelformat->bg_mask,
					buf->buffer.plb.pixelformat->bg_shift);
				printf("Mask textur: %8x Shift:%2d\n",
					buf->buffer.plb.pixelformat->texture_mask,
					buf->buffer.plb.pixelformat->texture_shift);
				for(j=0;j<buf->buffer.plb.pixelformat->size;j++)
					printf("Bit %d: %08x\n",j,
						buf->buffer.plb.pixelformat->bitmeaning[j]);
				break;
			default: 
				printf("Layout: Unknown\n");
				continue;	/* Skip it. Don't know it. */
		}
	}

	return 0;
}

/* Main function. Check parameters. Set up mode. Run tests.
 */
int
main(int argc,char **argv)
{
	int testnum;

	if (parse_args(argc,argv)) return 1;

	if (ggiInit() != 0) {
		fprintf(stderr, "%s: unable to initialize libggi, exiting.\n",
			argv[0]);
		exit(1);
	}

	if (setup_mode()) return 2;
	
	for (testnum=0;tests[testnum].name;testnum++) {
		if (!tests[testnum].active) continue;
		tests[testnum].func();
	}

	ggiClose(visual);
	ggiExit();	

	return 0;
}
