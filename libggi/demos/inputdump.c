/*
 * inputdump.c 
 *
 * by Andrew Apted  <andrew@ggi-project.org>
 *
 * This is a demonstration of LibGGI's functions and can be used as a
 * reference programming example.
 *
 *   This program is placed in the public domain and can be used freely
 *   for any purpose. It comes with absolutely NO WARRANTY, either
 *   expressed or implied, including, but not limited to the implied
 *   warranties of merchantability or fitness for a particular purpose.
 *   USE IT AT YOUR OWN RISK. The author is not responsible for any
 *   damage or consequences raised by use or inability to use this
 *   program.
 *
 * This program outputs (to stderr) information about the GII input
 * devices present and the events they produce.  Currently nothing
 * terribly useful is displayed on screen.
 *
 * USAGE:  inputdump  [ --mode <mode> ]  [ --target <target> ]
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <time.h>
#include <sys/time.h>
#include <math.h>

#include <ggi/ggi.h>

static struct timeval start_time;
static int do_full=0;


#define TO_SI(v,n)					   \
	((v->SI_mul == 0) ? (n) :			   \
	 (float) (v->SI_add + (n)) * (float) v->SI_mul /   \
	 (float) v->SI->SI_div * pow(2.0, v->SI_shift))

static void show_common(ggi_visual_t vis, gii_event *ev)
{
	int sec  = ev->any.time.tv_sec  - start_time.tv_sec;
	int usec = ev->any.time.tv_usec - start_time.tv_usec;

	while (usec < 0) {
		usec += 1000000;
		sec--;
	}

	fprintf(stderr, "    size=0x%02x origin=0x%08x "
		"time=%d.%06d err=%d\n", ev->any.size, ev->any.origin,
		sec, usec, ev->any.error);
}

static void show_key(ggi_visual_t vis, gii_key_event *ev)
{
	fprintf(stderr, "button=0x%02x label=0x%04x sym=0x%04x "
		"effect=0x%02x\n", ev->button, ev->label,
		ev->sym, ev->effect);
}

static void show_pmove(ggi_visual_t vis, gii_pmove_event *ev)
{
	fprintf(stderr, "x=%-3d y=%-3d z=%-3d wheel=%-3d\n",
		ev->x, ev->y, ev->z, ev->wheel);
}

static void show_pbutton(ggi_visual_t vis, gii_pbutton_event *ev)
{
	fprintf(stderr, "button=0x%02x\n", ev->button);
}

static void show_valuator(ggi_visual_t vis, gii_val_event *ev)
{
	int i;

	fprintf(stderr, "0x%02x..0x%02x =", ev->first,
		ev->first+ev->count-1);

	for(i=0; i < ev->count; i++) {
		fprintf(stderr, " %-6d", ev->value[i]);
	}

	fprintf(stderr, "\n");
}

static void show_devinfo(ggi_visual_t vis, gii_cmd_event *ev)
{	
	gii_event qev;
	gii_cmddata_getdevinfo *DI = (void *) ev->data;
	gii_cmddata_getvalinfo *VI = (void *) &qev.cmd.data;
	
	if (ev->origin & GII_EV_ORIGIN_SENDEVENT) {
		fprintf(stderr, "(empty query)\n");
		return;
	}
	
	fprintf(stderr, "short='%s' long='%s'\n"
		"    axes=%d buttons=%d generate=0x%06x from=0x%08x\n", 
		DI->shortname, DI->longname,
		DI->num_axes, DI->num_buttons, DI->can_generate,ev->origin);

	/* ask device for valuator info */

	if (DI->num_axes > 0) {
		qev.any.size   = sizeof(gii_cmd_event);
		qev.any.type   = evCommand;
		qev.any.origin = GII_EV_ORIGIN_NONE;
		qev.any.target = GII_EV_TARGET_ALL;
		qev.cmd.code   = GII_CMDCODE_GETVALINFO;

		VI->number = GII_VAL_QUERY_ALL;
		
		giiEventSend(ggiJoinInputs(vis, NULL), &qev);
	}
}

static void show_valinfo(ggi_visual_t vis, gii_cmd_event *ev)
{
	gii_cmddata_getvalinfo *VI = (void *) ev->data;
	
	if (ev->origin & GII_EV_ORIGIN_SENDEVENT) {
		fprintf(stderr, "(empty query)\n");
		return;
	}
	
	fprintf(stderr, "num=0x%02x short='%s' long='%s'\n"
		"    raw_range=%d..%d..%d unit=",
		VI->number, VI->shortname, VI->longname,
		VI->range.min, VI->range.center, VI->range.max);

	switch (VI->phystype) {
	    case GII_PT_TIME:            fprintf(stderr, "s");       break;
	    case GII_PT_FREQUENCY:       fprintf(stderr, "Hz");      break;
	    case GII_PT_LENGTH:          fprintf(stderr, "m");       break;
	    case GII_PT_VELOCITY:        fprintf(stderr, "m/s");     break;
	    case GII_PT_ACCELERATION:    fprintf(stderr, "m/s^2");   break;
	    case GII_PT_ANGLE:           fprintf(stderr, "rad");     break;
	    case GII_PT_ANGVELOCITY:     fprintf(stderr, "rad/s");   break;
	    case GII_PT_ANGACCELERATION: fprintf(stderr, "rad/s^2"); break;
	    case GII_PT_AREA:            fprintf(stderr, "m^2");     break;
	    case GII_PT_VOLUME:          fprintf(stderr, "m^3");     break;
	    case GII_PT_MASS:            fprintf(stderr, "kg");      break;
	    case GII_PT_FORCE:           fprintf(stderr, "N ");      break;
	    case GII_PT_PRESSURE:        fprintf(stderr, "Pa");      break;
	    case GII_PT_TORQUE:          fprintf(stderr, "Nm");      break;
	    case GII_PT_ENERGY:          fprintf(stderr, "J");       break;
	    case GII_PT_POWER:           fprintf(stderr, "W");       break;
	    case GII_PT_TEMPERATURE:     fprintf(stderr, "K");       break;
	    case GII_PT_CURRENT:         fprintf(stderr, "A");       break;
	    case GII_PT_VOLTAGE:         fprintf(stderr, "V");       break;
	    case GII_PT_RESISTANCE:      fprintf(stderr, "ohm)");    break;
	    case GII_PT_CAPACITY:        fprintf(stderr, "farad");   break;
	    case GII_PT_INDUCTIVITY:     fprintf(stderr, "henry");   break;
	    default:                     fprintf(stderr, "???");     break;
	}
	
	fprintf(stderr, "\n");
}

static void show_command(ggi_visual_t vis, gii_cmd_event *ev)
{
	switch (ev->code) {
		case GII_CMDCODE_GETDEVINFO:
			fprintf(stderr, "GetDevInfo: ");
			show_devinfo(vis, ev);
			return;

		case GII_CMDCODE_GETVALINFO:
			fprintf(stderr, "GetValInfo: ");
			show_valinfo(vis, ev);
			return;
	}

	fprintf(stderr, "code=%0x08x\n", ev->code);
}

static void show_event(ggi_visual_t vis, gii_event *ev)
{
	switch(ev->any.type)
	{
		case evKeyPress:
			fprintf(stderr, "KeyPress:    ");
			show_key(vis, &ev->key);
			break;

		case evKeyRepeat:
			fprintf(stderr, "KeyRepeat:   ");
			show_key(vis, &ev->key);
			break;

		case evKeyRelease:
			fprintf(stderr, "KeyRelease:  ");
			show_key(vis, &ev->key);
			break;

		case evValAbsolute:
			fprintf(stderr, "ValAbsolute: ");
			show_valuator(vis, &ev->val);
			break;

		case evValRelative:
			fprintf(stderr, "ValRelative: ");
			show_valuator(vis, &ev->val);
			break;

		case evPtrAbsolute:
			fprintf(stderr, "PtrAbsolute: ");
			show_pmove(vis, &ev->pmove);
			break;

		case evPtrRelative:
			fprintf(stderr, "PtrRelative: ");
			show_pmove(vis, &ev->pmove);
			break;

		case evPtrButtonPress:
			fprintf(stderr, "PtrButtonPress:   ");
			show_pbutton(vis, &ev->pbutton);
			break;

		case evPtrButtonRelease:
			fprintf(stderr, "PtrButtonRelease: ");
			show_pbutton(vis, &ev->pbutton);
			break;

		case evExpose:
			fprintf(stderr, "Expose: ");
			fprintf(stderr, "from=(%d,%d) size=(%d,%d)\n",
				ev->expose.x, ev->expose.y,
				ev->expose.w, ev->expose.h);
			break;

		case evCommand:
			fprintf(stderr, "Command: ");
			show_command(vis, &ev->cmd);
			break;

		case evInformation:
			fprintf(stderr, "Information: ");
			show_command(vis, &ev->cmd);
			break;

		default:
			fprintf(stderr, "Unknown: type=0x%02x\n",
				ev->any.type);
	}

	if (do_full) {
		show_common(vis, ev);
	}
}

static void setup_palette(ggi_visual_t vis)
{
	ggi_mode mode;

	int depth, numcols;

	ggi_color black  = { 0x0000, 0x0000, 0x0000 };
	ggi_color white  = { 0xffff, 0xffff, 0xffff };
	ggi_color blue   = { 0x0000, 0x0000, 0xffff };
	ggi_color yellow = { 0xffff, 0xffff, 0x0000 };

	ggi_color palette[256];


	ggiGetMode(vis, &mode);

	depth = GT_DEPTH(mode.graphtype);
	numcols = 1 << depth;

	if (depth < 3) {

		palette[0] = black;
		palette[1] = white;
		palette[2] = blue;
		palette[3] = yellow;

	} else if (depth <= 8) {
		int i;

		int rnum = (depth+1) / 3;
		int gnum = (depth+2) / 3;
		int bnum = (depth)   / 3;

		int rmask = (1 << rnum) - 1;
		int gmask = (1 << gnum) - 1;
		int bmask = (1 << bnum) - 1;

		for (i=0; i < numcols; i++) {

			int j=i, r, g, b;
			
			b = j & bmask;  j >>= bnum;
			g = j & gmask;  j >>= gnum;
			r = j & rmask;

			palette[i].r = r * 0xffff / rmask;
			palette[i].g = g * 0xffff / gmask;
			palette[i].b = b * 0xffff / bmask;
		}
        } else {
		ggiPanic("Palette > 256 colors not supported.\n");
	}

        ggiSetPalette(vis, 0, numcols, palette);
}

static void usage(void)
{
	fprintf(stderr, "USAGE:  inputdump  [ --mode <mode> ] "
		"[ --target <target> ] [ --full ]\n");
}

int main(int argc, char **argv)
{ 
	ggi_visual_t vis;
	ggi_mode mode;
	
	char *prog;
	char *target_str = NULL;

	gii_event ev;

	
	/* initialize */
	
	gettimeofday(&start_time, NULL);

	ggiParseMode("", &mode);


	/* handle args */

	prog = *argv++; argc--;

#define CMP_OPT(short, long, extra)  \
	((argc >= (extra+1)) && \
	 ((strcmp(*argv, short) == 0) ||  \
	  (strcmp(*argv, long) == 0)))

	while (argc > 0) {

		if (CMP_OPT("-h", "--help", 0)) {
			usage();
			exit(1);
		}

		if (CMP_OPT("-m", "--mode", 1)) {
			ggiParseMode(argv[1], &mode);
			argv += 2; argc -= 2;
			continue;
		}

		if (CMP_OPT("-t", "--target", 1)) {
			target_str = argv[1];
			argv += 2; argc -= 2;
			continue;
		}
			
		if (CMP_OPT("-f", "--full", 0)) {
			do_full=1; argv++; argc--;
			continue;
		}
			
		fprintf(stderr, "Unknown option '%s'.\n", *argv);
		usage();
		exit(1);
	}

#undef CMP_OPT


	/* setup graphics mode */

	if (ggiInit() != 0) {
		fprintf(stderr, "%s: unable to initialize libggi, "
			"exiting.\n", argv[0]);
		exit(1);
	}

	vis = ggiOpen(target_str, NULL);

	if (vis == NULL) {
		fprintf(stderr, "Failed to open visual.\n");
		ggiExit();
		exit(1);
	}

	ggiSetFlags(vis, GGIFLAG_ASYNC);

	ggiCheckMode(vis, &mode);

	if (ggiSetMode(vis, &mode) < 0) {
		fprintf(stderr, "Could not set mode.\n");
		ggiClose(vis);
		ggiExit();
		exit(1);
	}

	if (GT_SCHEME(mode.graphtype) == GT_PALETTE) {
		setup_palette(vis);
	}
	
	fprintf(stderr, "Mode is: ");
	ggiFPrintMode(stderr, &mode);
	fprintf(stderr, "\n");


	/* trigger GII to send information on all input devices */

	ev.any.size   = sizeof(gii_cmd_event);
	ev.any.type   = evCommand;
	ev.any.origin = GII_EV_ORIGIN_NONE;
	ev.any.target = GII_EV_TARGET_ALL;
	ev.cmd.code   = GII_CMDCODE_GETDEVINFO;
	
	giiEventSend(ggiJoinInputs(vis, NULL), &ev);
	

	/* main loop */

	for (;;) {
		ggiEventRead(vis, &ev, emAll);

		if ((ev.any.type == evKeyPress) && 
		    (ev.key.sym == GIIUC_Escape)) {
			break;
		} else {
			show_event(vis, &ev);
		}
	}

	ggiClose(vis);
	ggiExit();

	exit(0);
}
