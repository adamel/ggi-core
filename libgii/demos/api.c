#include <ggi/gg.h>
#include <ggi/gg-api.h>

/*
** The Listen API
 */
static gg_api_t listen;

#define LISTEN_PRIV(stem) ((struct listen_data*)API_PRIV(listen, stem))

struct listen_data {
	char * preferred;
};

void listenMusic(gg_stem_t stem, const char * music) {
	if (music == NULL)
		music = LISTEN_PRIV(stem)->preferred;
	printf("I listen to %s.\n", music);
}

void changeTaste(gg_stem_t stem, const char * new) {
	printf("I don't like %s anymore... I prefer %s from now.\n",
	       LISTEN_PRIV(stem)->preferred,
	       new);
	LISTEN_PRIV(stem)->preferred = new;
}

static int listen_attach(gg_api_t api, gg_stem_t stem) {
	printf("I start listening to music.\n");
	LISTEN_PRIV(stem)->preferred = "New Model Army";
	return GGI_OK;
}

static int listen_detach(gg_api_t api, gg_stem_t stem) {
	printf("I don't listen to music anymore.\n");
	return GGI_OK;
}


int main(int ac, char **av) {
	
	gg_stem_t o1;

	ggInit();
	ggInitRealm(NULL, 0, NULL, NULL);
	
	listen = ggNewAPI(NULL, "listen", sizeof(struct listen_data));
	listen->_api_ops.attach = listen_attach;
	listen->_api_ops.detach = listen_detach;
	
	o1 = ggNewStem(NULL);
	
	ggAttachAPI(listen, o1);
	listenMusic(o1, "Bauhaus");
	listenMusic(o1, NULL);
	changeTaste(o1, "Front Line Assembly");
	listenMusic(o1, NULL);
	
	/* should fail */
	ggDelAPI(listen, 0);
	
	ggDetachAPI(listen, o1);
	
	ggDelAPI(listen, 0);
	
	ggDelStem(o1);
	
	return 0;
}
