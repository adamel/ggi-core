/*
 * findleaks - (C) 1998 by Marcus Sundberg [marcus@ggi-project.org]
 *
 * Helps to find memory leaks in libggi and targets.
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <ggi/ggi.h>

ggi_visual_t *vis;

void
wait4key(void)
{
	getchar();
}

void
err(char *s,...)
{
	printf("Fatal error: ");
	printf(s);
	exit(1);
}

#ifdef __linux__
int pid;
char statpath[1024];

void
fill_info(void)
{
	pid = getpid();
	sprintf(statpath, "/proc/%d/status", pid);
}

long
get_size(void)
{
	long size=0;
	FILE *fil;
	char buf[1024];
	
	if ((fil = fopen(statpath, "r")) == NULL) {
		err("opening %s\n", statpath);
	}
	while (fgets(buf, 1023, fil) != NULL) {
		if (fscanf(fil, "VmSize:%ld", &size) == 1) break;
	}
	fclose(fil);
	return size;
}


void
inform_mem(char *info, long prev, long now)
{
	printf(info);
	printf("Used before: %6ld, Used after: %6ld,  Change: %6ld\n",
		   prev, now, now-prev);
}

#else

void
fill_info()
{
}

long
get_size(void)
{
	return 0;
}

void
inform_mem(char *info, long prev, long now)
{
	printf("Check memory stats now!\n");
	getchar();
}
#endif



int
main(int argc, char *argv[])
{
	int i;
	long prev, curr;
	fill_info();
	if (ggiInit() != 0)
		err("first ggiInit() failed!\n");

	prev = get_size();
	for (i=2; i <= 80; i++) {
		putchar('.');
		fflush(stdout);
		ggiExit();
		if (ggiInit() != 0)
			err("ggiInit() number %d failed\n", i);
	}
	curr = get_size();
	inform_mem("\nggiInit()\n", prev, curr);

	if ((vis = ggiOpen(NULL)) == NULL)
		err("first ggiOpen() failed!\n");

	prev = get_size();
	for (i=2; i < 20; i++) {
		putchar('.');
		fflush(stdout);
		ggiClose(vis);
		if ((vis = ggiOpen(NULL)) == NULL)
			err("ggiOpen() number %d failed\n", i);
	}
	curr = get_size();
	inform_mem("\nggiOpen()\n", prev, curr);

	return 0;
}
