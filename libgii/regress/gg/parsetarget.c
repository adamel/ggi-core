/* $Id$
******************************************************************************

   parsetarget - Regression test

   Copyright (C) 2004 Christoph Egger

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
#include <stdarg.h>
#include <stdio.h>
#include <string.h>


static void printteststart(const char *funcname)
{
	printf("%s: Run %s...", __FILE__, funcname);
	fflush(stdout);
}


static void printsuccess(void)
{
	printf("passed\n");
	fflush(stdout);
}


static void printfailure(const char *fmt, ...)
{
	va_list ap;

	va_start(ap, fmt);

	printf("failed!\n");
	vprintf(fmt, ap);
	fflush(stdout);

	va_end(ap);
}



static void testcase1(void)
{
	char buffer[1024];
	char *str = " \t";
	char *retstr;
	char *expected = "";

	printteststart(__PRETTY_FUNCTION__);

	/* Testcase: Passing a string with whitespaces only
	 * expects to return \0
	 */

	retstr = ggParseTarget(str, buffer, sizeof(buffer));

	if (strncmp(expected, retstr, 1) != 0) {
		printfailure("expected return value: \"%s\"\n"
			"actual return value: \"%s\"\n",
			expected, retstr);
		return;
	}

	printsuccess();
	return;
}


static void testcase2(void)
{
	char buffer[3];
	char *str = " \tdisplay-multi:(display-x:-noshm):(display-aa)";
	char *retstr;
	char *expected = "d";

	printteststart(__PRETTY_FUNCTION__);

	/* Testcase: Passing a string with an too short
	 * target buffer expects to fill out the buffer
	 * as much as possible, but not complete.
	 */

	retstr = ggParseTarget(str, buffer, sizeof(buffer));

	if (retstr != NULL) {
		printfailure("expected return value: \"%s\"\n"
			"actual return value: \"%s\"\n",
			"NULL", (retstr) ? retstr : "NULL");
		return;
	}

	if (strncmp(expected, buffer, 3) != 0) {
		printfailure("expected target value: \"%s\"\n"
			"actual target value: \"%s\"\n",
			expected, buffer);
		return;
	}

	printsuccess();
	return;
}



static void testcase3(void)
{
	char buffer[1024];
	char *str = " \tdisplay-multi:(display-x:-noshm):(display-aa)";
	char *retstr;
	char *expected = "display-x:-noshm";

	printteststart(__PRETTY_FUNCTION__);

	/* Testcase: Passing a string with valid arguments
	 * expects to return ":"
	 */

	retstr = ggParseTarget(&str[16], buffer, sizeof(buffer));

	if (retstr == NULL || strncmp(":", retstr, 1) != 0) {
		printfailure("expected return value: \"%s\"\n"
			"actual return value: \"%s\"\n",
			":", (retstr) ? retstr : "NULL");
		return;
	}

	if (strncmp(expected, buffer, 1024) != 0) {
		printfailure("expected target value: \"%s\"\n"
			"actual target value: \"%s\"\n",
			expected, buffer);
		return;
	}

	printsuccess();
	return;
}



static void testcase4(void)
{
	char buffer[1024];
	char *str = " \tdisplay-multi:(display-x:-noshm)):(display-aa)";
	char *retstr;
	char *expected = "display-multi:(display-x:-noshm)";

	printteststart(__PRETTY_FUNCTION__);

	/* Testcase: Passing a string with syntax errors
	 */

	retstr = ggParseTarget(str, buffer, sizeof(buffer));

	if (retstr != NULL) {
		printfailure("expected return value: \"%s\"\n"
			"actual return value: \"%s\"\n",
			"NULL", (retstr) ? retstr : "NULL");
		return;
	}

	if (strncmp(expected, buffer, 1024) != 0) {
		printfailure("expected target value: \"%s\"\n"
			"actual target value: \"%s\"\n",
			expected, buffer);
		return;
	}

	printsuccess();
	return;
}


static void testcase5(void)
{
	char buffer[1024];
	char *str = " \tdisplay-multi:((display-x:-noshm):()display-aa)";
	char *retstr;
	char *expected = "display-multi:((display-x:-noshm):()display-aa)";

	printteststart(__PRETTY_FUNCTION__);

	/* Testcase: Passing a string with syntax errors
	 */

	retstr = ggParseTarget(str, buffer, sizeof(buffer));

	if (retstr == NULL || strncmp("", retstr, 1) != 0) {
		printfailure("expected return value: \"%s\"\n"
			"actual return value: \"%s\"\n",
			"", (retstr) ? retstr : "NULL");
		return;
	}

	if (strncmp(expected, buffer, 1024) != 0) {
		printfailure("expected target value: \"%s\"\n"
			"actual target value: \"%s\"\n",
			expected, buffer);
		return;
	}

	printsuccess();
	return;
}




int main(void)
{
	testcase1();
	testcase2();
	testcase3();
	testcase4();
	testcase5();

	return 0;
}
