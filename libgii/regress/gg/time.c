/* $Id$
******************************************************************************

   time - Regression test for ggCurTime & friends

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

	uint32 expected_pause = 1000000;
	uint32 actual_pause;

	printteststart(__FILE__, __PRETTY_FUNCTION__, EXPECTED2PASS);

	/* Testcase: Check if time goes forward for over one minute.
	 */

	ggCurTime(&prev);
	for(i = 0; i < 65; ++i) {
		ggUSlumber(expected_pause);
		ggCurTime(&now);

		if (now.tv_sec < prev.tv_sec) {
			printfailure("Time went backwards."
				"ggCurTime() probably incorrect implemented.\n");
			return;
		}

#if 0		/* This is too precise. Consider, that the call of ggCurTime() also consumes time... */
		actual_pause = (now.tv_sec - prev.tv_sec) * 1000000 + (now.tv_usec - prev.tv_usec);
#endif
		actual_pause = (now.tv_sec - prev.tv_sec) * 1000000;
		if (actual_pause != expected_pause) {
			printfailure("expected pause: %i nanoseconds\n"
					"actual pause: %i nanoseconds\n"
					"ggUSlumber() probably incorrect implemented\n",
					expected_pause, actual_pause);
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
