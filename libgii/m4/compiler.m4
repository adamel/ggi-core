dnl Check CC specific characteristics





AC_DEFUN([GGI_CC_CHECKS],
[

AC_MSG_CHECKING([if $CC understands -std=c99])
save_CFLAGS="$CFLAGS"

CFLAGS="$CFLAGS -std=c99 -pedantic"
AC_COMPILE_IFELSE([
	AC_LANG_PROGRAM([[#include <stdio.h>]],
			[[printf("Hello World\n");]])
	], [have_stdc99=yes],
	[have_stdc99=no])

CFLAGS="$save_CFLAGS"

AC_MSG_RESULT($have_stdc99)


])
