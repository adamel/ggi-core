dnl Search for dlopen and friends

AC_DEFUN([GGI_CHECK_DLOPEN],
[

case "${host}" in
#  *-*-mingw* | *-*-cygwin*)
#	;;

  *-*-darwin* | *-*-rhapsody*)
	AC_CHECK_HEADERS(ApplicationServices/ApplicationServices.h	\
		mach-o/dyld.h)
	AC_CHECK_FUNCS(NSCreateObjectFileImageFromFile	\
		NSDestroyObjectFileImage)
	;;

  *)
	AC_CHECK_HEADERS(dlfcn.h link.h)
	AC_CHECK_FUNCS([dlopen])

	if test "x$ac_cv_func_dlopen" = "xno"; then
		AC_MSG_CHECKING([for dlopen in -ldl])
		save_LDFLAGS="$LDFLAGS"
		LDFLAGS="$LDFLAGS -ldl"
		AC_TRY_LINK([
			#include <dlfcn.h>
			#include <link.h>
			#include <stdio.h>
		],[
			dlopen(NULL, 0777);
		],
		[ac_cv_func_dlopen="yes"])
		LDFLAGS="$save_LDFLAGS"
		AC_MSG_RESULT($ac_cv_func_dlopen)
	fi

	if test "x$ac_cv_func_dlopen" = "xyes"; then
		AC_DEFINE(HAVE_DLOPEN)
	fi
	;;
esac

])
