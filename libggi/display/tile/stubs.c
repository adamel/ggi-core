/* 
   Code stolen from the graphics library for GGI.

   More seriously, these functions split the *Box, *HLine and *VLine
   operations into the component operations to the underlying "tile"
   visuals.  However, if using DirectBuffer, operations are done to the
   linear framebuffer by generic-linear-*, instead of using these functions.

   If you do any modifications, I would like you to send diffs to me
   to allow for collecting a more and more complete set of drivers and
   to improve existing ones.

   This library is free software; you can redistribute it and/or
   modify it under the terms of the GNU Library General Public
   License as published by the Free Software Foundation; either
   version 2 of the License, or (at your option) any later version.

   This library is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
   Library General Public License for more details.

   You should have received a copy of the GNU Library General Public
   License along with this library; if not, write to the Free
   Software Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
*/

#include "ggi-dl.h"
#include "tilevisual.h"

int GGIflush(ggi_visual *vis)
{
	struct TileHooks *tilehook = TILE_PRIV(vis);
	int i;
	
	for(i=0; i<tilehook->numvis; i++)
		ggiFlush(tilehook->vislist[i]);
	
	return 0;
}


/* Hack: Copy GC changes to each child visual. */

void GGIgcchanged(ggi_visual *vis, int mask)
{
	struct TileHooks *tilehook = TILE_PRIV(vis);
	int i;
	ggi_visual *currvis;
	
	for(i=0; i<tilehook->numvis; i++) {
		currvis = tilehook->vislist[i];
		memcpy(LIBGGI_GC(currvis), LIBGGI_GC(vis), sizeof(ggi_gc));
		if(currvis->opgc->gcchanged)
			currvis->opgc->gcchanged(currvis, mask);
	}
}


/* Draw a box. */

int GGIdrawbox(ggi_visual *vis, int sx, int sy, int sw, int sl)
{
	struct TileHooks *tilehook = TILE_PRIV(vis);
	ggi_coord cliptl, clipbr;
	int i, x, y, width, length, diff;

	for(i=0; i<tilehook->numvis; i++) {
		cliptl = tilehook->vis_origins[i];
		clipbr = tilehook->vis_clipbr[i];
		x = sx;
		y = sy;
		width = sw;
		length = sl;

		if (y < cliptl.y) {
			diff = cliptl.y - y;
			y     +=diff;
			length-=diff;
		}

		if (y + length > clipbr.y)
			length = clipbr.y - y;

		if (x < cliptl.x) {
			diff = cliptl.x - x;
			x     +=diff;
			width-=diff;
		}

		if (x + width > clipbr.x)
			width = clipbr.x - x;

		if (length <= 0 || width <= 0 )
			continue;

		ggiDrawBox(tilehook->vislist[i],
			x - cliptl.x, y - cliptl.y, width, length);
	}

	return 0;
}

int GGIcopybox(ggi_visual *vis,int x,int y,int width,int height,int nx,int ny)
{
	struct TileHooks *tilehook = TILE_PRIV(vis);
	ggi_coord cliptl, clipbr;
	int i;

	/* We check if both the source and destination of the copy are wholely
	   contained in one of the tile visuals.
	*/

	for(i=0; i<tilehook->numvis; i++) {
		cliptl = tilehook->vis_origins[i];
		clipbr = tilehook->vis_clipbr[i];

		if (	x < cliptl.x || y < cliptl.y ||
			x + width > clipbr.x || y + height > clipbr.y ||
			nx < cliptl.x || ny < cliptl.y ||
			nx + width > clipbr.x || ny + height > clipbr.y)
			continue;

		return ggiCopyBox(tilehook->vislist[i],
			x - cliptl.x, y - cliptl.y, width, height,
			nx - cliptl.x, ny - cliptl.y);
	}

	/* ARGGH!!! */
	ggiGetBox(vis, x, y, width, height, tilehook->buf);
	ggiPutBox(vis, nx, ny, width, height, tilehook->buf);

	return 0;
}

int GGIfillscreen(ggi_visual *vis)
{
	struct TileHooks *tilehook = TILE_PRIV(vis);
	int i;
	
	for(i = 0; i<tilehook->numvis; i++) 
		ggiFillscreen(tilehook->vislist[i]);

	return 0;
}

#if 0
int GGIputc(ggi_visual *vis,int x,int y,char c)
{
	int err=EOK;
	ggi_visual_t *vislist=TILE_PRIV(vis);
	while(*vislist) err=ggiPutc(*vislist++,x,y,c);

	return err;
}


int GGIputs(ggi_visual *vis,int x,int y,const char *str)
{
	int err=EOK;
	ggi_visual_t *vislist=TILE_PRIV(vis);
	while(*vislist) err=ggiPuts(*vislist++,x,y,str);

	return err;
}

int GGIdrawline(ggi_visual *vis,int x1,int y1,int x2,int y2)
{ 
	int err=EOK;
	ggi_visual_t *vislist=TILE_PRIV(vis);
	while(*vislist) err=ggiDrawLine(*vislist++,x1,y1,x2,y2);

	return err;
}
#endif

int GGIdrawhline(ggi_visual *vis,int sx,int sy,int sw)
{
	struct TileHooks *tilehook = TILE_PRIV(vis);
	ggi_coord cliptl, clipbr;
	int i, x, y, width, diff;

	for(i=0; i<tilehook->numvis; i++) {
		cliptl = tilehook->vis_origins[i];
		clipbr = tilehook->vis_clipbr[i];
		x = sx;
		y = sy;
		width = sw;

		if (y < cliptl.y || y >= clipbr.y)
			continue;

		if (x < cliptl.x) {
			diff = cliptl.x - x;
			x     +=diff;
			width-=diff;
		}

		if (x + width > clipbr.x)
			width = clipbr.x - x;

		if (width <= 0)
			continue;

		_ggiDrawHLine(tilehook->vislist[i],
			x - cliptl.x, y - cliptl.y, width);
	}

	return 0;
}

int GGIputhline(ggi_visual *vis,int sx,int sy,int sw,void *buffer)
{ 
	struct TileHooks *tilehook = TILE_PRIV(vis);
	int rowadd = (LIBGGI_FB_BPP(vis)+7)/8/sizeof(uint8);
        ggi_coord cliptl, clipbr;
	int i, x, y, width, diff;

	for(i=0; i<tilehook->numvis; i++) {
		cliptl = tilehook->vis_origins[i];
		clipbr = tilehook->vis_clipbr[i];
		x = sx;
		y = sy;
		width = sw;

		if (y < cliptl.y || y >= clipbr.y)
			continue;

		if (x < cliptl.x) {
			diff = cliptl.x - x;
			x     +=diff;
			width-=diff;
		} else {
			diff = 0;
		}

		if (x + width > clipbr.x)
			width = clipbr.x - x;

		if (width <= 0)
			continue;

		ggiPutHLine(tilehook->vislist[i],
			x - cliptl.x, y - cliptl.y, width,
			((uint8*)buffer + diff*rowadd));
	}

	return 0;
}

int GGIgethline(ggi_visual *vis,int sx,int sy,int sw,void *buffer)
{ 
	struct TileHooks *tilehook = TILE_PRIV(vis);
	int rowadd = (LIBGGI_FB_BPP(vis)+7)/8/sizeof(uint8);
	ggi_coord cliptl, clipbr;
	int i, x, y, width, diff;

	for(i=0; i<tilehook->numvis; i++) {
		cliptl = tilehook->vis_origins[i];
		clipbr = tilehook->vis_clipbr[i];
		x = sx;
		y = sy;
		width = sw;

		if (y < cliptl.y || y >= clipbr.y)
			continue;

		if (x < cliptl.x) {
			diff = cliptl.x - x;
			x     +=diff;
			width-=diff;
		} else {
			diff = 0;
		}

		if (x + width > clipbr.x)
			width = clipbr.x - x;

		if (width <= 0)
			continue;

		ggiGetHLine(tilehook->vislist[i],
			x - cliptl.x, y - cliptl.y, width,
			((uint8*)buffer + diff*rowadd));
	}

	return 0;
}

int GGIdrawvline(ggi_visual *vis,int sx,int sy,int sh)
{
	struct TileHooks *tilehook = TILE_PRIV(vis);
	ggi_coord cliptl, clipbr;
	int i, x, y, length, diff;

	for(i=0; i<tilehook->numvis; i++) {
		cliptl = tilehook->vis_origins[i];
		clipbr = tilehook->vis_clipbr[i];
		x = sx;
		y = sy;
		length = sh;

		if (x < cliptl.x || x >= clipbr.x)
			continue;

		if (y < cliptl.y) {
			diff = cliptl.y - y;
			y     +=diff;
			length-=diff;
		}

		if (y + length > clipbr.y)
			length = clipbr.y - y;

		if (length <= 0)
			continue;

		_ggiDrawVLine(tilehook->vislist[i], 
			x - cliptl.x, y - cliptl.y, length);
 	}

	return 0;
}

int GGIputvline(ggi_visual *vis,int sx,int sy,int sh,void *buffer)
{
	struct TileHooks *tilehook = TILE_PRIV(vis);
	int rowadd = (LIBGGI_FB_BPP(vis)+7)/8/sizeof(uint8);
	ggi_coord cliptl, clipbr;
	int i, x, y, length, diff;

	for(i=0; i<tilehook->numvis; i++) {
		cliptl = tilehook->vis_origins[i];
		clipbr = tilehook->vis_clipbr[i];
		x = sx;
		y = sy;
		length = sh;

		if (x < cliptl.x || x >= clipbr.x)
			continue;

		if (y < cliptl.y) {
			diff = cliptl.y - y;
			y     +=diff;
			length-=diff;
		} else {
			diff = 0;
		}

		if (y + length > clipbr.y)
			length = clipbr.y - y;

		if (length <= 0)
			continue;

		ggiPutVLine(tilehook->vislist[i], 
			x - cliptl.x, y - cliptl.y, length,
			((uint8*)buffer + diff*rowadd));
 	}

	return 0;
}

int GGIgetvline(ggi_visual *vis,int sx,int sy,int sh,void *buffer)
{
	struct TileHooks *tilehook = TILE_PRIV(vis);
	int rowadd = (LIBGGI_FB_BPP(vis)+7)/8/sizeof(uint8);
	ggi_coord cliptl, clipbr;
	int i, x, y, length, diff;

	for(i=0; i<tilehook->numvis; i++) {
		cliptl = tilehook->vis_origins[i];
		clipbr = tilehook->vis_clipbr[i];
		x = sx;
		y = sy;
		length = sh;

		if (x < cliptl.x || x >= clipbr.x)
			continue;

		if (y < cliptl.y) {
			diff = cliptl.y - y;
			y     +=diff;
			length-=diff;
		} else {
			diff = 0;
		}

		if (y + length > clipbr.y)
			length = clipbr.y - y;

		if (length <= 0)
			continue;

		ggiGetVLine(tilehook->vislist[i], 
			x - cliptl.x, y - cliptl.y, length,
			((uint8*)buffer + diff*rowadd));
 	}

	return 0;
}

int GGIdrawpixel(ggi_visual *vis,int x,int y)
{
	struct TileHooks *tilehook = TILE_PRIV(vis);
	ggi_coord cliptl, clipbr;
	int i;

	for(i=0; i<tilehook->numvis; i++) {
		cliptl = tilehook->vis_origins[i];
		clipbr = tilehook->vis_clipbr[i];

		if (x < cliptl.x || y < cliptl.y ||
			x >= clipbr.x || y >= clipbr.y)
			continue;

		/* Do we disallow overlapping tiles? */
		_ggiDrawPixel(tilehook->vislist[i], 
			x - cliptl.x, y - cliptl.y);
	}
	
	return 0;
}

int GGIputpixel(ggi_visual *vis,int x,int y,ggi_uint col)
{ 
	struct TileHooks *tilehook = TILE_PRIV(vis);
	ggi_coord cliptl, clipbr;
	int i;

	for(i=0; i<tilehook->numvis; i++) {
		cliptl = tilehook->vis_origins[i];
		clipbr = tilehook->vis_clipbr[i];

		if (x < cliptl.x || y < cliptl.y ||
			x >= clipbr.x || y >= clipbr.y)
			continue;

		/* Do we disallow overlapping tiles? */
		ggiPutPixel(tilehook->vislist[i], 
			x - cliptl.x, y - cliptl.y, col);
	}
	
	return 0;
}

int GGIgetpixel(ggi_visual *vis,int x,int y,ggi_uint *col)
{ 
	struct TileHooks *tilehook = TILE_PRIV(vis);
	ggi_coord cliptl, clipbr;
	int i;

	for(i=0; i<tilehook->numvis; i++) {
		cliptl = tilehook->vis_origins[i];
		clipbr = tilehook->vis_clipbr[i];

		if (x < cliptl.x || y < cliptl.y ||
			x >= clipbr.x || y >= clipbr.y)
			continue;

		return ggiGetPixel(tilehook->vislist[i], 
			x - cliptl.x, y - cliptl.y, col);
	}
	
	return -1;
}
