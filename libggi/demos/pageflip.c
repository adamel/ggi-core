/* 
   pageflip.c

   Usage: ./pageflip [number_of_frames]

   Test new multiple buffering functions of libGGI.

   by Steve Cheng <steve@ggi-project.org>
   This is placed into the public domain.  Use for anything you want.
   
 */

#include <stdio.h>
#include <stdlib.h>
#include <ggi/ggi.h>

int main(int argc, char *argv[])
{
	ggi_visual_t	vis;
	ggi_mode	mode;
	/* Table of foreground colors */
	ggi_color	col[7] = { {0xffff, 0, 0},
				   {0, 0xffff, 0},
				   {0, 0, 0xffff},
				   {0xffff, 0xffff, 0},
				   {0, 0xffff, 0xffff},
				   {0xffff, 0, 0xffff},
				   {0xffff, 0xffff, 0xffff} };
	int		frames = 4;
	int		i, c;
	char		buf[80];

	if(argc>1) {
		if(!sscanf(argv[1], "%d", &frames))
			fprintf(stderr, "Invalid argument.\n");
	}

	/* Initialize libGGI */
	if(ggiInit()) {
		fprintf(stderr, "Cannot initialize libGGI!\n");
		return EXIT_FAILURE;
	}
	
	/* Open default visual */
	vis = ggiOpen(NULL);
	if(!vis) {
		fprintf(stderr, "Cannot open default visual!\n");
		ggiExit();
		return EXIT_FAILURE;
	}
	
	/* Set visual to async mode (drawing not immediate) */
	ggiSetFlags(vis, GGIFLAG_ASYNC);

	/* Set default mode, but with multiple buffering */
	mode.frames = frames;
	mode.visible.x = mode.visible.y = GGI_AUTO;
	mode.virt.x = mode.virt.y = GGI_AUTO;
	mode.graphtype = GT_AUTO;
	mode.dpp.x = mode.dpp.y = GGI_AUTO;
	
	if(ggiSetMode(vis, &mode)) {
		fprintf(stderr, "Cannot set mode!\n");
		ggiClose(vis);
		ggiExit();
		return EXIT_FAILURE;
	}
	
	/* Frames may have been GGI_AUTO, and gets changed to 
	   the real number of frames (usually 1 though) */
	frames = mode.frames;

	/* Write something into each frame */
	for (i = 0; i<frames; i++) {

		if(ggiSetWriteFrame(vis, i)) {
			fprintf(stderr, "Cannot set write frame!\n");
			ggiClose(vis);
			ggiExit();
			return EXIT_FAILURE;
		}
		/* Use different colors for different frames */
		ggiSetGCForeground(vis, ggiMapColor(vis, col + i%8));
		sprintf(buf, "Hello World #%d!       Press 'q' to quit.", i);
		ggiPuts(vis, 0, 0, buf);
	}	

	/* Cycle through frames */
	i = 0;
	do {
		if(ggiSetDisplayFrame(vis, i)) {
			fprintf(stderr, "Cannot set display frame!\n");
			ggiClose(vis);
			ggiExit();
			return EXIT_FAILURE;
		}
		i++;
		if (i == frames) i = 0;

		/* Wait */
		c = ggiGetc(vis);

		/* Q key or escape is quit. */
	} while (c != 'q' && c != 'Q' && c != 27 /* Escape */);
	
	ggiClose(vis);
	ggiExit();
	return EXIT_SUCCESS;
}
