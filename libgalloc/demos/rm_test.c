/*
******************************************************************************

   Test of the Range Manager.

   Authors:	2001 Brian S. Julin	[bri@calyx.com]
  
   This code is placed in the public domain and may be used freely for any
   purpose.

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

#include <ggi/internal/galloc.h>

#define RULER_STEP 4

int draw_ruler(ggi_visual_t vis, 
	       int x, int y, int w, int h, 
	       int step, ggi_pixel color)
{
	int i;

	ggiSetGCForeground(vis, color);
	for (i = x; i < w; i += RULER_STEP * step) {
		ggiDrawVLine(vis, i, y * RULER_STEP, h * RULER_STEP);
	}	/* for */

	return 0;
}	/* draw_ruler */


int draw_range(ggi_visual_t vis, int yoff, int visy,
	       rm_rangelist r, int idx)
{
	ggi_color scratch;

	scratch.r = (idx * 43 % 255) * 255;
	scratch.b = ((idx * 43 + 80) % 255) * 255;
	scratch.g = ((idx * 43 - 80) % 255) * 255;
	scratch.a = 0;

	ggiSetGCForeground(vis, ggiMapColor(vis, &scratch));

	ggiDrawBox(vis, 
		RM_START(r,idx) * RULER_STEP, 
		(idx + yoff) * RULER_STEP, 
  		RM_W(r,idx) * RULER_STEP,
		RULER_STEP);

	ggiDrawVLine(vis,
		RM_START(r,idx) * RULER_STEP,
		(RM_ALIGN(r,idx) + 1) * RULER_STEP,
		visy - RM_ALIGN(r,idx) * RULER_STEP);

	ggiDrawVLine(vis,
		RM_END(r,idx) * RULER_STEP,
		(idx + yoff) * RULER_STEP,
		visy - (idx + yoff) * RULER_STEP);


	return 0;

}	/* draw_range */



int draw_rangelist(ggi_visual_t vis,
		   int yoff, int visx, int visy, rm_rangelist r)
{
	int idx, bar;

	idx = bar = 0;
	while (RM_OWNER(r, idx) != NULL) {
		if (!bar && RM_START(r,idx) == 0) bar = idx + 1;
		draw_range(vis, yoff + (!!bar), visy, r, idx);
		idx++;
	}	/* while */

	return bar;
}	/* draw_rangelist */


static int do_demo(ggi_visual_t vis)
{
	int rc = 0;
	ggi_mode mode;
	ggi_pixel white, black, red;
	ggi_color scratch;
	int visx, visy, goal;
	rm_rangelist nc, j;

	ggiSetSimpleMode(vis, GGI_AUTO, GGI_AUTO, GGI_AUTO, GGI_AUTO);

	ggiGetMode(vis, &mode);
	visx = mode.visible.x;
	visy = mode.visible.y;
	
	ggiSetColorfulPalette(vis);

	scratch.r = scratch.b = scratch.g = 0xffff;
	scratch.a = 0;
	white = ggiMapColor(vis, &scratch);

	scratch.a = scratch.b = scratch.g = 0x0000;
	scratch.r = 0xffff;
	red = ggiMapColor(vis, &scratch);

	scratch.a = scratch.r = scratch.b = scratch.g = 0x0000;
	black = ggiMapColor(vis, &scratch);

	ggiSetGCBackground(vis,black);
	ggiSetGCForeground(vis,white);

	draw_ruler(vis, 0, 1 , visx, 1, 1, white);
	draw_ruler(vis, 0, 2 , visx, 1, 2, white);
	draw_ruler(vis, 0, 3 , visx, 1, 3, white);
	draw_ruler(vis, 0, 4 , visx, 1, 4, white);
	draw_ruler(vis, 0, 5 , visx, 1, 5, white);
	draw_ruler(vis, 0, 6 , visx, 1, 6, white);
	draw_ruler(vis, 0, 7 , visx, 1, 7, white);
	draw_ruler(vis, 0, 8 , visx, 1, 8, white);
	draw_ruler(vis, 0, 9 , visx, 1, 9, white);
	draw_ruler(vis, 0, 10, visx, 1, 10, white);

	goal = 20;

	rm_init(&nc);
	/*              w	h	a	str	sta */
	rm_add(nc, vis,	15,	0,	5,	0,	105);
	rm_add(nc, vis,	8,	0,	1,	0,	91);
	rm_add(nc, vis,	10,	0,	3,	0,	24);
	rm_add(nc, vis,	30,	0,	10,	0,	50);
	rm_add(nc, vis,	6,	0,	1,	0,	35);
	rm_add(nc, vis,	2,	0,	4,	0,	100);

	rm_init(&j);
	rm_add(j, vis,	rand()%20 + 1,	0,	rand()%9 + 1,	0,	0);
	rm_add(j, vis,	rand()%20 + 1,	0,	rand()%9 + 1,	0,	0);
	rm_add(j, vis,	rand()%20 + 1,	0,	rand()%9 + 1,	0,	0);

	rc = draw_rangelist(vis, 11, visx, visy, nc);
	ggiSetGCForeground(vis,white);
	ggiDrawBox(vis, 0, 17 * RULER_STEP, visx, RULER_STEP);
	ggiDrawBox(vis, 0, 18 * RULER_STEP, visx, RULER_STEP);
	ggiDrawBox(vis, (goal -1) * RULER_STEP, 17 * RULER_STEP, 
		   RULER_STEP, visy);
	draw_rangelist(vis, 19, visx, visy, j);

	for (;;) {

		ggi_event ev;

                struct timeval timeout={0,1000};

                ggiEventPoll(vis, emAll, &timeout);
                usleep(timeout.tv_usec);

		while (ggiEventsQueued(vis, emAll)) {
			ggiEventRead(vis, &ev, emAll);

			switch(ev.any.type) {
			case evKeyPress:
			case evKeyRepeat:

				switch(ev.key.sym) {
				case GIIK_Enter:

				  rc = rm_squish(2, visx/RULER_STEP, nc, j);
				  ggiSetGCForeground(vis, rc ? black : red);
				  ggiFillscreen(vis);
				  draw_ruler(vis, 0, 1 , visx, 1, 1, white);
				  draw_ruler(vis, 0, 2 , visx, 1, 2, white);
				  draw_ruler(vis, 0, 3 , visx, 1, 3, white);
				  draw_ruler(vis, 0, 4 , visx, 1, 4, white);
				  draw_ruler(vis, 0, 5 , visx, 1, 5, white);
				  draw_ruler(vis, 0, 6 , visx, 1, 6, white);
				  draw_ruler(vis, 0, 7 , visx, 1, 7, white);
				  draw_ruler(vis, 0, 8 , visx, 1, 8, white);
				  draw_ruler(vis, 0, 9 , visx, 1, 9, white);
				  draw_ruler(vis, 0, 10, visx, 1, 10, white);
				  draw_rangelist(vis, 11, visx, visy, nc);
				  ggiSetGCForeground(vis,white);
				  ggiDrawBox(vis, 0, 17 * RULER_STEP, 
					     visx, RULER_STEP);
				  ggiDrawBox(vis, (goal - 1) * RULER_STEP, 
					     17 * RULER_STEP,RULER_STEP,visy);
				  rm_add(j,vis,rand()%20+1,0,rand()%9+1,0,0);
				  rm_add(j,vis,rand()%20+1,0,rand()%9+1,0,0);
				  rc = draw_rangelist(vis, 18, visx, visy, j);
				  ggiSetGCForeground(vis,white);
				  ggiDrawBox(vis, 0, (17 + rc) * RULER_STEP, 
					     visx, RULER_STEP);


					break;

				case GIIUC_Escape:
					goto cleanup;

				}	/* switch */
			}	/* switch */	
		}	/* while */


		ggiFlush(vis);
	}	/* for */



cleanup:

	return rc;
}	/* do_demo */



int main(void)
{
	ggi_visual_t vis;

	/* Initialize LibGGI */
	if (ggiInit() != 0) {
		fprintf(stderr, "Unable to initialize LibGGI\n");
		exit(1);
	}
	
	/* Open the default visual */
	if ((vis = ggiOpen(NULL)) == NULL) {
		ggiPanic("Unable to open default visual\n");
	}
	
	/* Turn on asynchronous mode (which should always be used) */
	ggiSetFlags(vis, GGIFLAG_ASYNC);

	/* Try the rm functions */
	do_demo(vis);
	
	/* Close visual */
	ggiClose(vis);

	/* Deinitialize LibGGI */
	ggiExit();

	return 0;
}	/* main */
