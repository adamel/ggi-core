#include <ggi/gg.h>

int main(int ac, char **av) {
	gg_bundle bundle;
	void * addr;
	int i;

	if (ac < 2) {
		printf("Usage: %s <location> [symbol] [symbol] ...\n", av[0]);
		return 0;
	}
	if (ggInit() < 0) {
		printf("ggInit failed.\n");
		return 0;
	}
	
	bundle = ggGetBundle(av[1], 0);
	if (bundle == NULL) {
		printf("ggGetBundle(\"%s\") failed.\n", av[1]);
		ggExit();
		return 0;
	}
	
	for(i=2;i<ac;i++) {
		addr = ggBundleLookup(bundle, av[i]);
		printf("%s : %p\n", av[i], addr);
	}
	
	ggDropBundle(bundle);
	ggExit();
	return 0;
}
