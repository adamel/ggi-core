dnl Check CC specific characteristics


AC_DEFUN([GGI_CC_CHECK4_OPTION],
[

AC_MSG_CHECKING([if $CC has -$1 option])
save_CFLAGS="$CFLAGS"

CFLAGS="$CFLAGS -$1"
AC_COMPILE_IFELSE([
	AC_LANG_PROGRAM([[#include <stdio.h>]],
			[[printf("Hello World\n");]])
	], [cc_tmp=yes],
	[cc_tmp=no])

dnl Only set CFLAGS back on failure
if test "$cc_tmp" != "yes"; then
	CFLAGS="$save_CFLAGS"
fi

AC_MSG_RESULT($cc_tmp)

AS_VAR_SET(m4_tolower([cc_has_$1]), $cc_tmp)

])
