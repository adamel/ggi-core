/* TODO:
 *
 * 1) change ggUSleep macro in system.h to _gg_usleep (in plat.h?)
 * 2) Add autoconf test OS sleep returns non-int --> _GG_USLEEP_NEEDS_RETVAL
 * 3) Ditto, OS sleep rejects large usecs (EINVAL) --> _GG_USLEEP_LIM_1000000
 * 4) Polish up this file (includes, proofread, test, copyright, etc)
 * 5) Do we need to ever massage ggCurTime like this?
 */

#define TVDIF(tv1, tv2) \
tv2.tv_sec -= tv1.tv_sec;				\
if (tv2.tv_usec < tv1.tv_usec) {			\
	tv2.tv_sec--;					\
	tv2.tv_usec += 1000000 - tv1.tv_usec;		\
} else tv2.tv_usec -= tv1.tv_usec;


#ifdef _GG_USLEEP_LIM_1000000

/* We have a pedantic usleep, so we have to split up calls into 1 sec chunks */

int ggUSleep (int usecs) {
	struct timeval tv1, tv2;
	int usecs2;

	ggCurTime(&tv1);
	usecs2 = usecs;
	/* We could check each call for interrupt, but why bother? */
	while (usecs2 >= 1000000) {
		_gg_usleep(999999);
		usecs2 -= 999999;
	}
	_gg_usleep(usecs2);
	ggCurTime(&tv2);

	TVDIF(tv1, tv2);

	if (tv2.tv_sec < usecs / 1000000) return -1;
	if (tv2.tv_usec < usecs % 1000000) return -1;
	return 0;
}

#else

#ifdef _GG_USLEEP_NEEDS_RETVAL

int ggUSleep (int usecs) {
	struct timeval tv1, tv2;

	ggCurTime(&tv1);
	_gg_usleep(usecs);
	ggCurTime(&tv2);

	TVDIF(tv1, tv2);

	if (tv2.tv_sec < usecs / 1000000) return -1;
	if (tv2.tv_usec < usecs % 1000000) return -1;
	return 0;
}

#else
#define ggUSleep(usecs) _gg_usleep(usecs)
#endif

#endif

void ggUSlumber(int usecs) {
	struct timeval tv1, tv2;

	ggCurTime(&tv1);

	while (ggUSleep(usecs)) {
		ggCurTime(&tv2);
		TVDIF(tv1, tv2);
		if (tv2.tv_sec > usecs / 1000000) return;
		if (tv2.tv_sec) usecs -= 1000000 * tv2.tv_sec;
		else if (tv2.tv_usec < usecs % 1000000) return;
		usecs -= tv2.tv_usec;
		ggCurTime(&tv1);
	}
}
