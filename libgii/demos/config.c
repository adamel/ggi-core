#include <ggi/gg.h>

int main(int ac, char **av) {
	struct gg_config_match_iter match;
	char buffer[1024];
	void * cfg = NULL;
	
	if (ac != 3) {
		printf("usage: %s <config file> <target name>\n", av[0]);
		exit(0);
	}
	ggInit();
	ggLoadConfig(av[1], &cfg);
	
	match.name = av[2];
	ggConfigMatchIter(cfg, &match);
	GG_ITER_FOREACH(&match) {
		printf("Found \"%s\" at \"%s\" with symbol \"%s\".\n",
		       match.name, match.location, match.symbol);
	}
	GG_ITER_DONE(&match);
	ggFreeConfig(cfg);
	ggExit();
}
