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

void test_gii_showevent(ggi_event *ev)
{
	int y;
	
	switch(ev->any.type)
	{
		case evKeyPress:
			printf("KeyPress    ");goto showkey;
		case evKeyRelease:
			printf("KeyRelease  ");
			showkey:
			printf("sym=%4x label=%4x code=%4x\n",
				ev->key.sym,ev->key.label,ev->key.code);
			break;
		case evValAbsolute:
			printf("ValAbsolute ");goto showval;
		case evValRelative:
			printf("ValAbsolute ");
			showval:
			for(y=0;y<ev->val.changed;y++)
				printf("[%2d]=%d",ev->val.first+y,ev->val.value[y]);
			printf("\n");
			break;
		default:
			printf("event: type=%d\n",ev->any.type);
			for(y=0;y<ev->any.size;y++)
				printf("%02x  ",((unsigned char *)ev)[y]);
			printf("\n");
	}
}

void test_gii_poll(gii_input_t inp, struct timeval *tval)
{
	ggi_event_mask	mask;
	ggi_event	event;
	struct timeval	tv= {0,0};

	mask=giiEventPoll(inp,emAll,tval);
	printf("0x%8x=giiEventPoll(%p,emAll,&{%d,%d});\n",mask,inp,tval->tv_sec,tval->tv_usec);
	if (mask) 
	{
		printf("0x%8x ",mask);
		giiEventRead(inp,&event,emAll);
		test_gii_showevent(&event);
	}
	while(mask)
	{
		mask=giiEventPoll(inp,emAll,&tv);
		if (mask) 
		{
			printf("0x%8x ",mask);
			giiEventRead(inp,&event,emAll);
			test_gii_showevent(&event);
		}
	}
}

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
	char text[128];
	struct timeval tval;

 	gii_input_t inp,inp2;

	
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
			"%s: unable to open stdin-source, exiting.\n",
			argv[0]);
		ggiExit();
		exit(1);
	}
	printf("Doing test of input-stdin.\n");
	for(x=0;x<10;x++)
	{
		tval.tv_sec = 0;
		tval.tv_usec = 100000*x;
		test_gii_poll(inp,&tval);
	}
	printf("Doing test of input-pcjoy.\n");
	if ((inp2=giiOpen("input-pcjoy",NULL)) == NULL) {
		fprintf(stderr,
			"%s: unable to open pcjoy-source, exiting.\n",
			argv[0]);
		ggiExit();
		exit(1);
	}
	for(x=0;x<10;x++)
	{
		tval.tv_sec = 0;
		tval.tv_usec = 100000*x;
		test_gii_poll(inp2,&tval);
	}
	printf("Joining inputs.\n");
	giiJoinInputs(inp,inp2);
	/* Note that this mend inp2 into inp. That is you may not call
	   giiClose(inp2) - this happens together with giiClose(inp) ! */
	for(x=0;x<10;x++)
	{
		tval.tv_sec = 1*x;
		tval.tv_usec = 0;
		test_gii_poll(inp,&tval);
	}

	giiClose(inp);
	
	/* Now close down LibGGI. */
	ggiExit();	

	/* Terminate the program.*/
	return 0;
}
