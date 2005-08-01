#include "config.h"
#include <ggi/gg.h>

struct my_iter {
	struct gg_iter iter;
	int left;
};

static int myIterNext(struct my_iter * i) {
	if(i->left--)
		return ITER_YIELD;
	return ITER_DONE;
}

static void myIterInit(struct my_iter *i, int from) {
	GG_ITER_PREPARE(i, myIterNext, NULL);
	i->left = from;
}

int main(int ac, char **av) {
	struct my_iter i;
	
	myIterInit(&i, 20);
	GG_ITER_FOREACH(&i) {
		printf("iter %i.\n",i.left);
	}
	GG_ITER_DONE(&i);
	return 0;
}
