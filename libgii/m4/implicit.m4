dnl Check if -Werror-implicit-function-declaration kills the build.

dnl AIX 4.2 is missing a prototype for (at least) snprintf
dnl Cygwin 1.5.11 is missing a prototype for (at least) siginterrupt.

AC_DEFUN([GGI_CHECK_IMPLICIT_DECLARATIONS],
[

AC_CHECK_HEADERS([string.h strings.h signal.h])

AC_CHECK_DECLS([strncasecmp, snprintf, siginterrupt],[],[],
		[#ifdef HAVE_SIGNAL_H
		#include <signal.h>
		#endif])

AC_CHECK_FUNCS([strncasecmp snprintf siginterrupt])

if test "x$ac_cv_have_decl_strncasecmp" = "xno" -a \
	"x$ac_cv_func_strncasecmp" = "xyes"; then
  implicit_declarations="yes"
fi

if test "x$ac_cv_have_decl_snprintf" = "xno" -a \
	"x$ac_cv_func_snprintf" = "xyes"; then
  implicit_declarations="yes"
fi

if test "x$ac_cv_have_decl_siginterrupt" = "xno" -a \
	"x$ac_cv_func_siginterrupt" = "xyes"; then
  implicit_declarations="yes"
fi

AC_MSG_CHECKING(if the system is missing declarations)
if test "x$implicit_declarations" = "xyes"; then
  AC_MSG_RESULT(yes)
else
  AC_MSG_RESULT(no)
fi

])
