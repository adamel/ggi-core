dnl Requires GGI_CHECKOS have been run before
dnl Optional: Predefine $mutextype
dnl Return: $mutextype and $THREADLIB

AC_DEFUN([GGI_MUTEXTYPE],
[

dnl Set default mutextype if not already specified via configure
if test -z "$mutextype"; then
	mutextype="builtin"
fi
THREADLIB=""


dnl First check for OS specific thread support

dnl Win32:
AC_CHECK_HEADERS([windows.h])
AC_MSG_CHECKING(for win32 critical sections)
if test "$mutextype" = "builtin" -a "x$ac_cv_header_windows_h" = "xyes"; then
	AC_MSG_RESULT(yes)
	mutextype="win32"
	THREADLIB=""
else
	AC_MSG_RESULT(no)
fi



dnl Check for pthread library

AC_CHECK_HEADERS([pthread.h])
have_pthread=no
if test "$mutextype" = "builtin" -a "$ac_cv_header_pthread_h" = "yes"; then
	AC_MSG_CHECKING(for pthread library)
	TMP_SAVE_LIBS=$LIBS
	LIBS="$LIBS -lpthread"

	AC_TRY_RUN([
		#define __C_ASM_H /* fix for retarded Digital Unix headers */
		#include <pthread.h>
		pthread_mutex_t mtex;
		int main(void)
		{
			if (pthread_mutex_init(&mtex, NULL) == 0) return 0;
			return 1;
		}
	],[
		AC_MSG_RESULT(yes)
		have_pthread=yes
		THREADLIB="-lpthread"
	],[
		AC_MSG_RESULT(no)
		if test "$host_os" = "openbsd3.0"; then
			_pthread="-pthread"
		else
			_pthread="-lc_r"
		fi
		AC_MSG_CHECKING(for pthread_mutex_init in $_pthread)
		LIBS="$TMP_SAVE_LIBS $_pthread"
		AC_TRY_RUN([
			#include <pthread.h>
			pthread_mutex_t mtex;
			int main(void)
			{
				if (pthread_mutex_init(&mtex, NULL) == 0) return 0;
				return 1;
			}
		],[
			AC_MSG_RESULT(yes)
			have_pthread=yes
			THREADLIB="$_pthread"
		],[
			AC_MSG_RESULT(no)
		])
	])
	LIBS=$TMP_SAVE_LIBS

	dnl Use pthread library if present
	if test "$have_pthread" = "yes"; then
		mutextype="pthread"
	fi
fi

AC_SUBST(THREADLIB)

])
