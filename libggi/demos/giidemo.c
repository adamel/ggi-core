/*
 * giidemo.c - (c) 1998 Andreas Beck   becka@ggi-project.org
 *
 * This is a demonstration of LibGII's functions and can be used as a 
 * reference programming example.
 *
 *   This software is placed in the public domain and can be used freely
 *   for any purpose. It comes without any kind of warranty, either
 *   expressed or implied, including, but not limited to the implied
 *   warranties of merchantability or fitness for a particular purpose.
 *   Use it at your own risk. the author is not responsible for any damage
 *   or consequences raised by use or inability to use this program.
 */

/* Include the necessary headers used for e.g. error-reporting.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

/* Include the LibGGI declarations.
 */
#include <ggi/ggi.h>
#include <ggi/gii.h>

/* The main routine.
 * It will just open a gii_input and do some basic tests.
 */
int main(int argc, char **argv)
{
	/* First we define a bunch of variables we will access throughout the
	 * main() function. Most of them are pretty meaningless loop-counters
	 * and helper-variables.
	 */
	int x,y,err;
	ggi_event_mask	mask;
	ggi_event	event;
	char text[128];
	struct timeval tval;

 	gii_input_t inp;

	
	/* Initialize the GGI library. This must be called before any other 
	 * GGI function. As we use the builtin-GII.
	 */
	if (ggiInit() != 0) {
		fprintf(stderr, "%s: unable to initialize libggi, exiting.\n",
			argv[0]);
		exit(1);
	}

	/* Open some input.
	 */
	if ((inp=giiOpen("input-stdin",NULL)) == NULL) {
		fprintf(stderr,
			"%s: unable to open default visual, exiting.\n",
			argv[0]);
		ggiExit();
		exit(1);
	}
	for(x=0;x<10;x++)
	{
		tval.tv_sec = 0;
		tval.tv_usec = 100000*x;
		mask=giiEventPoll(inp,emAll,&tval);
		printf("0x%8x=giiEventPoll(%p,emAll,&{0,%d});\n",mask,inp,tval.tv_usec);
		if (mask) 
		{
			giiEventRead(inp,&event,emAll);
			printf("event: type=%d\n",event.any.type);
			for(y=0;y<event.any.size;y++)
				printf("%02x ",((unsigned char *)&event)[y]);
			printf("\n");
		}
	}

	giiClose(inp);
	
	/* Now close down LibGGI. */
	ggiExit();	

	/* Terminate the program.*/
	return 0;
}
