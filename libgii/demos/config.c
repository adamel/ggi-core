#include <ggi/gg.h>

int main(int ac, char **av) {
	void * _;
	char * location, * symbol;
	char buffer[1024];
	void * cfg;
	
	if (ac != 3) {
		printf("usage: %s <config file> <target name>\n", av[0]);
		exit(0);
	}
	ggInit();
	cfg = ggLoadConfig(av[1]);
	_ = NULL;
	while(ggMatchConfig(cfg, av[2], &location, &symbol, &_)) {
		printf("Found \"%s\" at \"%s\" with symbol \"%s\".\n", av[2], location, symbol);
	}
	/*
	printf("%i\n", ggConfigExpandAlias(cfg, av[3], buffer, sizeof(buffer)));
	printf("\"%s\" expands to \"\".\n", av[3], buffer);
	*/
	ggFreeConfig(cfg);
	ggExit();
}
