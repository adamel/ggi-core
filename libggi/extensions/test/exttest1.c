/* $Id$
***************************************************************************

   Test extension test.

   Copyright (C) 1997 Uwe Maurer - uwe_maurer@t-online.de
   Copyright (C) 1998 Andreas Beck - becka@ggi-project.org
  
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

***************************************************************************
*/

#include <stdio.h>

#include <ggi/ggi.h>
#include <ggi/ggi_ext.h>

#include "test1.h"
#include "test2.h"

int
main(void)
{
	ggi_visual_t vis1,vis2;
	int temp;
	ggiInit();
	printf("O.K.\n");

	temp=ggiTest1Init();printf("Init1 : %i\n",temp);
	temp=ggiTest1Init();printf("Init1b: %i\n",temp);

	vis1=ggiOpen("display-memory",NULL);
	ggiSetGraphMode(vis1,320,200,320,200,GT_8BIT);
	ggiSetGraphMode(vis1,320,400,320,400,GT_8BIT);

	ggiTest1Attach(vis1);
	ggiSetGraphMode(vis1,320,400,320,400,GT_8BIT);
	ggiTest1Attach(vis1);
	ggiTest1PrintLocaldata(vis1);
/*	ggiTest2PrintLocaldata(vis1); This is illegal. Should hopefully segfault. */
	ggiTest1SetLocaldata  (vis1,"Localdata1 changed.");
	ggiTest1PrintLocaldata(vis1);
	ggiTest1Detach(vis1);
	ggiTest1Detach(vis1);
	ggiTest1Detach(vis1);

	temp=ggiTest2Init();printf("Init2 : %i\n",temp);

	vis2=ggiOpen("display-memory",NULL);
	ggiSetGraphMode(vis2,320,200,320,200,GT_8BIT);

	ggiTest2Attach(vis2);
	ggiTest2Attach(vis2);
	ggiTest2PrintLocaldata(vis2);
	ggiTest2SetLocaldata  (vis2,"Hello ! Test !");
	ggiTest2PrintLocaldata(vis2);
	ggiTest2Detach(vis2);
	ggiTest2Detach(vis2);
	ggiTest2Detach(vis2);

	ggiClose(vis1);
	ggiClose(vis2);

	ggiTest2Exit();
	ggiTest2Exit();

	ggiTest1Exit();
	ggiTest1Exit();
	ggiTest1Exit();

	ggiExit();
	return 0;
}
