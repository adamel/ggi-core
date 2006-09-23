#include <ggi/gg.h>
#include <ggi/gg-api.h>

/*
** The Listen API
*/


/*
**  API specific data that will be found on a stem implementing the
**  listen API
*/
struct listen_data {
	const char * preferred;
};

/*
**  The macro to retreive that structure on a stem.
*/
#define LISTEN_DATA(stem) STEM_API_DATA(stem, (&listen), struct listen_data*)
#define LISTEN_PRIV(stem) STEM_API_PRIV(stem, (&listen))

static int  listen_init(struct gg_api *);
static int  listen_attach(struct gg_api *, struct gg_stem *);
static void listen_detach(struct gg_api *, struct gg_stem *);

/*
**  The singleton structure for the listen API, registered to the
**  realm.
*/
static struct gg_api listen = GG_API("listen",GG_VERSION(0,0,1,0),listen_init);

static int listen_init(struct gg_api *api) {
	api->ops.attach = listen_attach;
	api->ops.detach = listen_detach;
	return GGI_OK;
}

/*
**  Called the first time the listen API is attached on the stem
*/
static int listen_attach(struct gg_api *api, struct gg_stem *stem) {
	printf("I start listening to music.\n");
	if((LISTEN_PRIV(stem) = malloc(sizeof(struct listen_data))) == NULL) {
		return GGI_ENOMEM;
	}
	LISTEN_DATA(stem)->preferred = "New Model Army";
	return GGI_OK;
}

/*
**  Called when the API is really detached from this stem
*/
static void listen_detach(struct gg_api *api, struct gg_stem *stem) {
	free(LISTEN_PRIV(stem));
	printf("I don't listen to music anymore.\n");
}


/*
**  Part of the public listen API.
*/
static void listenMusic(struct gg_stem *stem, const char * music) {
	if (music == NULL)
		music = LISTEN_DATA(stem)->preferred;
	printf("I listen to %s.\n", music);
}

/*
**  Part of the public listen API.
*/
static void changeTaste(struct gg_stem *stem, const char *new)
{
	printf("I don't like %s anymore... I prefer %s from now.\n",
	       LISTEN_DATA(stem)->preferred,
	       new);
	LISTEN_DATA(stem)->preferred = new;
}


static int _apiChange(void *arg, int flag, void *data)
{
	struct gg_api_change *change;

	change = (struct gg_api_change *)data;

	printf("API CHANGE: api \"%s\" on stem %p code %i\n",
	       change->api->name,
	       (void *)change->stem,
	       flag);
	return 0;
}

/*
**
*/
int main(int ac, char **av) {
	
	struct gg_stem *o1;
	struct gg_observer *obs;
	
	o1 = ggNewStem(NULL);
	
	obs = ggAddObserver(ggGetPublisher(NULL,o1,GG_PUBLISHER_API_CHANGE),
			    &_apiChange,
			    NULL);
	
	ggAttach(&listen, o1);
	listenMusic(o1, "Bauhaus");
	listenMusic(o1, NULL);
	changeTaste(o1, "Front Line Assembly");
	listenMusic(o1, NULL);
	ggDetach(&listen, o1);
	ggDelObserver(obs);
	ggDelStem(o1);
	
	o1 = ggNewStem(&listen, NULL);
	changeTaste(o1, "Nick Cave");
	ggDelStem(o1);
	
	o1 = ggNewStem(&listen, NULL);
	ggAttach(&listen, o1);
	changeTaste(o1, "Nick Cave");
	/*  should complain about listen remaining */
	ggDelStem(o1);
	

	return 0;
}
