/* $Id$
******************************************************************************

   time - Regression test for ggCurTime

   Copyright (C) 2004 Peter Ekberg

   This software is placed in the public domain and can be used freely
   for any purpose. It comes without any kind of warranty, either
   expressed or implied, including, but not limited to the implied
   warranties of merchantability or fitness for a particular purpose.
   Use it at your own risk. the author is not responsible for any damage
   or consequences raised by use or inability to use this program.

******************************************************************************
*/

#include "config.h"

#include <ggi/internal/gg.h>

#include "../common.inc.c"


static void testcase1(void)
{
	struct timeval prev, now;
	int i;

	printteststart(__FILE__, __PRETTY_FUNCTION__);

	/* Testcase: Check if time goes forward for over one minute.
	 */

	ggCurTime(&prev);
	for(i = 0; i < 65; ++i) {
		ggUSlumber(1000000);
		ggCurTime(&now);
		if(now.tv_sec < prev.tv_sec) {
			printfailure("Time went backwards\n");
			return;
		}
		prev = now;
	}

	printsuccess();
	return;
}


int main(void)
{
	testcase1();

	printsummary();

	return 0;
}
