dnl Requires GGI_CHECKOS have been run before
dnl Optional: Predefine $mutextype
dnl Return: $mutextype and $THREADLIB

AC_DEFUN([GGI_MUTEXTYPE],
[

dnl Set mutextype to autodetect (yes) if not already
dnl specified via configure
if test -z "$mutextype"; then
	mutextype="yes"
fi
THREADLIB=""


dnl Check for pthread library

if test "$mutextype" = "yes" -o \
	"$mutextype" = "pthread"; then

AC_CHECK_HEADERS([pthread.h])
have_pthread=no
if test "$ac_cv_header_pthread_h" = "yes"; then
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
		if test "$host_os" = "openbsd3.0" -o \
			"$host_os" = "freebsd5.1" -o \
			"$host_os" = "freebsd4.10"; then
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
fi

dnl Use pthread library if present
if test "$have_pthread" = "yes"; then
	mutextype="pthread"
elif test "$mutextype" = "pthread"; then
	mutextype="no"
fi

fi


dnl Check for OS specific thread support

if test "$mutextype" = "yes" -o \
	"$mutextype" = "win32"; then

dnl Win32 (after pthread since pthread is prefered on cygwin)
AC_CHECK_HEADERS([windows.h])
AC_MSG_CHECKING(for win32 semaphores)
if test "x$ac_cv_header_windows_h" = "xyes"; then
	AC_MSG_RESULT(yes)
	mutextype="win32"
	THREADLIB=""
else
	AC_MSG_RESULT(no)
	if test "$mutextype" = "win32"; then
		mutextype="no"
	fi
fi

fi


dnl Fall back to builtin mutexes, if nothing else was found

if test "$mutextype" = "yes" -o \
	"$mutextype" = "no"; then
	mutextype="builtin"
fi

AC_SUBST(THREADLIB)

])
