/* 
   Graphics library for GGI.

   Copyright (C) 1997 Jason McMullan - jmcc@ggi-project.org
   Copyright (C) 1995 Andreas Beck - becka@ggi-project.org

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

/********************************/
/* draw/get/put a vertical line */
/********************************/
int GGIdrawvline(ggi_visual *vis,int x,int y,int height)
{
	for(;height>0;height--,y++) 
		ggiDrawPixel(vis,x,y);	
	
	return 0;
}

int GGIdrawvline_nc(ggi_visual *vis,int x,int y,int height)
{
	for(;height>0;height--,y++) 
		ggiDrawPixelNC(vis,x,y);	
	
	return 0;
}

int GGIputvline(ggi_visual *vis,int x,int y,int height,void *buffer)
{
	int rowadd = (LIBGGI_PIXFMT(vis)->size+7)/8/sizeof(uint8);

	for(;height>0;height--,y++)
	{
		ggiPutPixel(vis,x,y,*((int *)buffer));	/* OUCH ! FIXME !!! */	
		buffer=(uint8 *)buffer + rowadd;
	}
	
	return 0;
}

int GGIgetvline(ggi_visual *vis,int x,int y,int height,void *buffer)
{
	int rowadd = (LIBGGI_PIXFMT(vis)->size+7)/8/sizeof(uint8);

	for(;height>0;height--,y++)
	{
		ggiGetPixel(vis,x,y,buffer);	
		buffer=(uint8 *)buffer + rowadd;
	}

	return 0;
}


