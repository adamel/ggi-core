dnl Check CC specific characteristics


AC_DEFUN([GGI_CC_CHECKS],
[

AC_MSG_CHECKING([if $CC understands -pedantic])
save_CFLAGS="$CFLAGS"

CFLAGS="$CFLAGS -pedantic"
AC_COMPILE_IFELSE([
	AC_LANG_PROGRAM([[#include <stdio.h>]],
			[[printf("Hello World\n");]])
	], [have_pedantic=yes],
	[have_pedantic=no])

dnl Only set CFLAGS back on failure
if test "$have_pedantic" != "yes"; then
	CFLAGS="$save_CFLAGS"
fi

AC_MSG_RESULT($have_pedantic)

])
