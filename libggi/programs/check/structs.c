/*
 * structs.c - (c) 1998 Andreas Beck   becka@ggi-project.org
 *
 * This is a demonstration of LibGGI's functions and can be used as a
 * reference programming example.
 *
 *   This software is placed in the public domain and can be used freely
 *   for any purpose. It comes without any kind of warranty, either
 *   expressed or implied, including, but not limited to the implied
 *   warranties of merchantability or fitness for a particular purpose.
 *   Use it at your own risk. the author is not responsible for any damage
 *   or consequences raised by use or inability to use this program.
 */

/*
 * This is a GGI test application.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <sys/times.h>

#include <ggi/ggi.h>


struct {
	ggi_visual_t vis;
	int sx,sy,vx,vy;
} mode;

/**********************************************************************/

ggi_uint white_pixel;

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
					for (testnum=0;tests[testnum].name;testnum++)
					{
						if (strcmp(tests[testnum].name,argv[x]+2)==0 ||
						    strcmp("all",              argv[x]+2)==0 )
							tests[testnum].active=1;
					} break;
				default:
					fprintf(stderr,"%s: Unknown switch '%s' !\n\n",argv[0],argv[x]);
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

/* Set the default mode. And do all the work. We might want to split 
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

	if ((mode.vis=ggiOpen(NULL)) == NULL) {
		fprintf(stderr,
			"unable to open default visual, exiting.\n");
		exit(1);
	}

	if (0==(err=ggiSetGraphMode(mode.vis,GGI_AUTO,GGI_AUTO,GGI_AUTO,GGI_AUTO,GT_AUTO))) {

		ggiGetMode(mode.vis,&gmode);
		mode.sx=gmode.visible.x;
		mode.sy=gmode.visible.y;
		mode.vx=gmode.virt.x;
		mode.vy=gmode.virt.y;
		printf("Graph mode %dx%d (%dx%d virt)\n",
			mode.sx,mode.sy,mode.vx,mode.vy);
	}

	if (err) {
		fprintf(stderr,"Can't set mode\n");
		return 1;
	}

	map[0].r=0xFFFF;
	map[0].g=0xFFFF;
	map[0].b=0xFFFF;
	white_pixel=ggiMapColor(mode.vis, &map[0]);
	printf("white=%d\n",white_pixel);

	pixfmt = ggiGetPixelFormat(mode.vis);

	printf("Pixel format: depth=%d, size=%d\n"
		"red_mask=%x, green_mask=%x, blue_mask=%x, alpha_mask=%x\n"
		"clut_mask=%x, fg_mask=%x, bg_mask=%x, texture_mask=%x\n\n",
		pixfmt->depth, pixfmt->size, 
		pixfmt->red_mask, pixfmt->green_mask, pixfmt->blue_mask, pixfmt->alpha_mask,
		pixfmt->clut_mask, pixfmt->fg_mask, pixfmt->bg_mask, pixfmt->texture_mask);

	for (i = 0; ; i++) {
		buf = ggiDBGetBuffer(mode.vis, i);
		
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

	srandom(time(NULL));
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

	ggiClose(mode.vis);
	ggiExit();	

	return 0;
}
