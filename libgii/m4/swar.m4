
AC_DEFUN([AC_CC_CAN_CPUID],
[AC_CACHE_CHECK(whether CC can assemble cpuid instruction, ac_cc_can_cpuid,
        [ AC_TRY_LINK(,[unsigned long a,b,c,d,in; 
	asm("cpuid": "=a" (a), "=b" (b), "=c" (c), "=d" (d) : "a" (in));
	return d;],
	ac_cc_can_cpuid=yes, ac_cc_can_cpuid=no)])
	if test $ac_cc_can_cpuid = yes; then
	     AC_DEFINE(CC_CAN_CPUID)
	fi
])
