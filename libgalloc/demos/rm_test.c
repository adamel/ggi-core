/*
******************************************************************************

   Test of the Range Manager.

   Authors:     2001 Eric Faurot     [eric.faurot@info.unicaen.fr]
  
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

#include <ggi/ggi.h>
#include <ggi/mmutil.h>

ggi_visual_t vis;
ggi_mode mode;

ggi_pixel black;
ggi_pixel grey;
ggi_pixel white;

ggi_pixel red;
ggi_pixel green;
ggi_pixel blue;

#define LINEHEIGHT 12

#define MIN(a,b) (a<b?a:b)


void draw_block(size_t x, size_t l) {
	int sx,sy,w,remaining;
	sy=(x/mode.visible.x)*LINEHEIGHT;
	sx=x%mode.visible.x;
	remaining=l;
	while(remaining) {
		w=MIN(mode.visible.x-sx,remaining);
		ggiDrawBox(vis,sx,sy+1,w,LINEHEIGHT-1);
		sy+=LINEHEIGHT;
		remaining-=w;
		sx=0;
	}
}

void draw_range(rm_range_list_t * rm, int idx) {
	int i;
	size_t off;
	
	off=RM_START(rm,idx);
	ggiSetGCForeground(vis,*((ggi_pixel *)RM_OWNER(rm,idx)));
	for(i=0;i<RM_HEIGHT(rm,idx);i++) {
		draw_block(off,RM_WIDTH(rm,idx));
		off+=RM_STRIDE(rm,idx);
	}
}

void display_chunk(rm_chunk_list_t * rl, ggi_pixel color) {
	int i;
	ggiSetGCForeground(vis,color);
	for(i=0;i<rl->count;i++) {
		draw_block(CHK_START(rl,i),CHK_WIDTH(rl,i));
	}
}

void display_clean() {
	ggiSetGCForeground(vis,black);
	ggiFillscreen(vis);
}

void display_wait() {
	ggiFlush(vis);
	ggiGetc(vis);
}

void display_grid(ggi_pixel color, int max) {
	int x,y,i;
	int count;

	ggiSetGCForeground(vis,color);
	
	count=max;
	y=0;
	while(count>0) {
		y+=LINEHEIGHT;
		x=MIN(mode.visible.x,count);
		ggiDrawHLine(vis,0,y,x);
		count-=mode.visible.x;
		for(i=0;i<x/5;i++) {
			ggiDrawVLine(vis,(i+1)*5,y-(LINEHEIGHT/(4-(2*(i%2))))+1,LINEHEIGHT/(4-(2*(i%2))));
		}
	}
	ggiDrawVLine(vis,x,y-LINEHEIGHT+1,LINEHEIGHT);
}

void display_list(rm_range_list_t * rm) {
	int i;
	for(i=0;i<rm->count;i++) {
		draw_range(rm,i);
	}
}

int display_init() {
	ggi_color c;
	ggiInit();
	vis=ggiOpen(NULL);
	ggiSetGraphMode(vis,640,480,640,480,GGI_AUTO);
	ggiSetFlags(vis,GGIFLAG_ASYNC);
	ggiSetEventMask(vis,emKey);
	ggiGetMode(vis,&mode);
	c.r=0x0; c.g=0x0; c.b=0x0;          black = ggiMapColor(vis, &c);
	c.r=0x8f8f; c.g=0x8f8f; c.b=0x8f8f; grey  = ggiMapColor(vis, &c);
	c.r=0xffff; c.g=0xffff; c.b=0xffff; white = ggiMapColor(vis, &c);
	c.r=0xffff; c.g=0x0000; c.b=0x0000; red = ggiMapColor(vis, &c);
	c.r=0x0000; c.g=0xffff; c.b=0x0000; green = ggiMapColor(vis, &c);
	c.r=0x0000; c.g=0x0000; c.b=0xffff; blue = ggiMapColor(vis, &c);
	return 0;
}

int display_exit() {
	ggiClose(vis);
	return ggiExit();
}

int main() {
  int i;
  int size=10000;
  rm_range_list_t * rm1;
  rm_range_list_t * rm2;
  rm_range_t r;
  size_t offset;
  rm_chunk_list_t * cl1;

  display_init();

  printf("-------------- range list  -----------------\n");


  rm_list_init(&rm1);
  rm_list_print(rm1,size);
  
  display_clean();
  display_list(rm1);
  display_grid(grey,size);
  display_wait();

  r.attribute.start=0;
  r.attribute.width=70;
  r.attribute.height=20;
  r.attribute.stride=120;
  r.attribute.owner=&red;
  rm_list_add(rm1,&r);
  
  r.attribute.start=3000;
  r.attribute.width=200;
  r.attribute.height=20;
  r.attribute.stride=210;
  r.attribute.owner=&blue;
  rm_list_add(rm1,&r);
  
  rm_list_print(rm1,size);

  display_clean();
  display_list(rm1);
  display_grid(grey,size);
  display_wait();

  rm_list_exit(&rm1);

  printf("-------------- chunk allocating -----------------\n");

  rm_chunk_init(&cl1,size);
 
  rm_chunk_print(cl1);

  display_clean();
  display_chunk(cl1,green);
  display_grid(grey,size);
  display_wait();

  offset=r.attribute.start;

  for(i=0;i<r.attribute.height;i++) {
	  rm_chunk_use(cl1,offset,r.attribute.width);
	  offset+=r.attribute.stride;
	  rm_chunk_print(cl1);
	  
	  display_clean();
	  display_chunk(cl1,green);
	  display_grid(grey,size);
	  display_wait();  
  }

  printf("-------------- chunk freeing -----------------\n");

  rm_chunk_exit(&cl1);

  rm_chunk_init(&cl1,size);
  rm_chunk_print(cl1);

  rm_chunk_use(cl1,0,size);
  rm_chunk_print(cl1);

  display_clean();
  display_chunk(cl1,green);
  display_grid(grey,size);
  display_wait();
  offset=r.attribute.start;
  for(i=0;i<r.attribute.height;i++) {
	  rm_chunk_free(cl1,offset,r.attribute.width);
	  offset+=r.attribute.stride;
	  rm_chunk_print(cl1);
	  
	  display_clean();
	  display_chunk(cl1,green);
	  display_grid(grey,size);
	  display_wait();  
  }

  printf("done\n");

  display_exit();

  return 0;
}
