/* ------------------------------------------------------------------------
 *	libtele.c
 * ------------------------------------------------------------------------
 *
 *	Copyright (c) 1998  Andrew Apted  <andrew@ggi-project.org>
 *
 *	This program is free software; you can redistribute it and/or
 *	modify it under the terms of the GNU Library General Public
 *	License as published by the Free Software Foundation; either
 *	version 2, or (at your option) any later version.
 *
 *	You should have received a copy of the GNU Library General
 *	Public License along with this program; see the file
 *	COPYING.LGPL.  If not, write to the Free Software Foundation,
 *	Inc., 59 Temple Place - Suite 330, Boston, MA 02111-1307, USA
 *
 * -------------------------------------------------------------------------
 */

#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

#include <sys/types.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/un.h>

#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#include <ggi/ggi.h>

#include "libtele.h"


static int test_endianness(void)
{
	/* NOTE: this function may well bogus.
	 */

	T_Long value = 27;

	if (* ((unsigned char *) &value) == 27) {
		return TELE_LITTLE_ENDIAN;
	}

	return TELE_BIG_ENDIAN;
}

static T_Long calc_initial_seq_ctr(void)
{
	struct timeval tv;

	gettimeofday(&tv, NULL);

	return (T_Long) tv.tv_sec * 1103515245 + (T_Long) tv.tv_usec;
}

static void reverse_longwords(TeleEvent *ev)
{
	T_Long *start;
	int count;

	start = (T_Long *) ev;
	start++;

	for (count = ev->rawstart - 1; count > 0; count--) {
		
		T_Long val = *start;

		*start++ = ((val & 0xff000000) >> 24) |
		           ((val & 0x00ff0000) >>  8) |
		           ((val & 0x0000ff00) <<  8) |
		           ((val & 0x000000ff) << 24);
	}
}


/* ---------------------------------------------------------------------- */


static int do_poll_event(int fd)
{
	fd_set fds;

	int err;

	do {
		struct timeval tv;

		FD_ZERO(&fds);
		FD_SET(fd, &fds);

		tv.tv_sec = tv.tv_usec = 0;
	
		err = select(fd+1, &fds, NULL, NULL, &tv);

	} while ((err < 0) && (errno == EINTR));

	if (err < 0) {
		perror("libtele: poll_event");
		return 0;
	}

	return FD_ISSET(fd, &fds);
}

static int do_read_event(int sock_fd, TeleEvent *ev)
{
	int num;
	int count;

	unsigned char *buf = (unsigned char *) ev;


	/* read first byte (which is the size) */

	do {
		num = read(sock_fd, buf, 1);

	} while ((num < 0) && (errno == EINTR));
	
	if (num < 0) {
		switch (errno) {
			case EPIPE:
			case ECONNRESET: case ECONNABORTED:
			case ESHUTDOWN:  case ETIMEDOUT:

				return TELE_ERROR_SHUTDOWN;
		}

		perror("libtele: read_event");
		return num; 
	}

	if ((num == 0) || (ev->size <= 1)) {
		/* End of file */
		return TELE_ERROR_SHUTDOWN;
	}

	if (ev->size < TELE_MINIMAL_EVENT) {
		fprintf(stderr, "libtele: received bogus event! "
			"(size=%d)\n", ev->size);
		return TELE_ERROR_BADEVENT;
	}

	/* read rest of event */

	count = ev->size*4 - 1;
	buf++;

	while (count > 0) {

		num = read(sock_fd, buf, count);

		if (num > 0) {
			buf   += num;
			count -= num;
		}

		if (num == 0) {
			/* End of file */
			return TELE_ERROR_SHUTDOWN;
		}

		if ((num < 0) && (errno == EINTR)) {
			/* introitus interruptus :) */
			continue;
		}

		if (num < 0) {
			switch (errno) {
				case EPIPE:
				case ECONNRESET: case ECONNABORTED:
				case ESHUTDOWN:  case ETIMEDOUT:
				
					return TELE_ERROR_SHUTDOWN;
			}

			perror("libtele: read_event");
			return num; 
		}
	}
		
	if (((ev->endian != TELE_BIG_ENDIAN) &&
	     (ev->endian != TELE_LITTLE_ENDIAN)) ||
	    (ev->rawstart > ev->size)) {

		fprintf(stderr, "libtele: received bogus event!\n");
		return TELE_ERROR_BADEVENT;
	}

	return ev->size*4;
}

static int do_write_event(int sock_fd, TeleEvent *ev)
{
	int num;
	int count = ev->size*4;

	unsigned char *buf = (unsigned char *) ev;

	while (count > 0) {

		num = write(sock_fd, buf, count);

		if (num > 0) {
			buf   += num;
			count -= num;
		}

		if ((num < 0) && (errno == EINTR)) {
			/* exodus interruptus :) */
			continue;
		}

		if (num < 0) {
			switch (errno) {
				case EPIPE:
				case ECONNRESET: case ECONNABORTED:
				case ESHUTDOWN: case ETIMEDOUT:
				
					return TELE_ERROR_SHUTDOWN;
			}

			perror("libtele: write_event");
			return num; 
		}
	}

	return ev->size*4;
}

static void *do_prepare_event(TeleEvent *event, TeleEventType type, 
			      int data_size, int raw_size,
			      T_Long sequence)
{
	TeleEvent *ev = event;
	
	int size = TELE_MINIMAL_EVENT + ((data_size + raw_size + 3) / 4);

	struct timeval cur_time;

	
	if ((data_size % 4) != 0) {
		fprintf(stderr, "DO_PREPARE_EVENT: ILLEGAL DATA SIZE ! "
			"(%d bytes)\n", data_size);
		exit(1);
	}

	if (size > 255) {
		fprintf(stderr, "DO_PREPARE_EVENT: ILLEGAL SIZE ! "
			"(%d longwords)\n", size);
		exit(1);
	}

	gettimeofday(&cur_time, NULL);

	ev->size = size;
	ev->rawstart = TELE_MINIMAL_EVENT + (data_size / 4);

	ev->type = type;
	ev->device = 0;
	ev->sequence = sequence;
	
	ev->time.sec  = cur_time.tv_sec;
	ev->time.nsec = cur_time.tv_usec * 1000;

	return (void *) ev->data;
}


/* ---------------------------------------------------------------------- */


static int tclient_open_unix(TeleClient *c, int display)
{
	struct sockaddr_un dest_un;

	int err;


	c->inet = 0;
	c->display = display;
	c->endianness = test_endianness();

	dest_un.sun_family = AF_UNIX;
	sprintf(dest_un.sun_path, "%s%d", TELE_FIFO_BASE, c->display);

	c->sock_fd = socket(AF_UNIX, SOCK_STREAM, 0);

	if (c->sock_fd < 0) {
		perror("tclient: socket");
		return -1;
	}

	do {
		err = connect(c->sock_fd, (struct sockaddr *) &dest_un, 
			      sizeof(dest_un));
	} while ((err < 0) && (errno == EINTR));

	if (err < 0) {
		perror("tclient: connect");
		close(c->sock_fd);
		return -1;
	}

	return TELE_OK;
}

static int tclient_open_inet(TeleClient *c, int display)
{
	struct sockaddr_in dest_in;

	int err;

	c->inet = 1;
	c->display = display;
	c->endianness = test_endianness();

	dest_in.sin_family      = AF_INET;
	dest_in.sin_port        = TELE_PORT_BASE + c->display;
	dest_in.sin_addr.s_addr = INADDR_ANY;

	c->sock_fd = socket(AF_INET, SOCK_STREAM, 0);

	if (c->sock_fd < 0) {
		perror("tclient: socket");
		return -1;
	}

	do {
		err = connect(c->sock_fd, (struct sockaddr *) &dest_in, 
			      sizeof(dest_in));
	} while ((err < 0) && (errno == EINTR));

	if (err < 0) {
		perror("tclient: connect");
		close(c->sock_fd);
		return -1;
	}

	return TELE_OK;
}

int tclient_open(TeleClient *c, int display)
{
	int err;

	if ((display < 0) || (display > 19)) {
		fprintf(stderr, "tclient: Bad display (%d).\n", display);
		return -1;
	}
	
	if (display < 10) {
		fprintf(stderr, "tclient: Trying inet socket...\n");

		err = tclient_open_inet(c, display % 10);
	} else {
		fprintf(stderr, "tclient: Trying unix socket...\n");

		err = tclient_open_unix(c, display % 10);
	}

	if (err < 0) {
		return err;
	}

	/* Block pipe signals so we can detect the other end
	 * disappearing without being killed ourselves.
	 */
	signal(SIGPIPE, SIG_IGN);
	
	/* Calculate sequence counter */

	c->seq_ctr = calc_initial_seq_ctr();
	
	return err;
}
	
int tclient_close(TeleClient *c)
{
	close(c->sock_fd);

	return TELE_OK;
}

void *tclient_new_event(TeleClient *c, TeleEvent *event, 
		        TeleEventType type, int data_size, int raw_size)
{
	event->endian = c->endianness;

	c->seq_ctr++;

	return do_prepare_event(event, type, data_size, raw_size,
				c->seq_ctr);
}

int tclient_poll(TeleClient *c)
{
	return do_poll_event(c->sock_fd);
}

int tclient_read(TeleClient *c, TeleEvent *event)
{
	int result = do_read_event(c->sock_fd, event);

	if (result < 0) {
		return result;
	}

	if (c->endianness != event->endian) {
		reverse_longwords(event);
		event->endian = TELE_REVERSE_ENDIAN;
	} else {
		event->endian = TELE_NORMAL_ENDIAN;
	}

	return result;
}

int tclient_write(TeleClient *c, TeleEvent *event)
{
	return do_write_event(c->sock_fd, event);
}


/* ---------------------------------------------------------------------- */


int tserver_init(TeleServer *s, int display)
{
	struct sockaddr_un me_un;
	struct sockaddr_in me_in;

	struct sockaddr *me;	
	int me_len;

	int inet = (display < 10);

	if ((display < 0) || (display > 19)) {
		fprintf(stderr, "tserver: Bad display (%d).\n", display);
		return -1;
	}
	
	display %= 10;

	s->inet = inet;
	s->display = display;
	s->endianness = test_endianness();

	if (s->inet) {
		fprintf(stderr, "tserver: Creating inet socket...\n");

		me_in.sin_family      = AF_INET;
		me_in.sin_port        = TELE_PORT_BASE + display;
		me_in.sin_addr.s_addr = INADDR_ANY;

		me = (struct sockaddr *) &me_in;
		me_len = sizeof(me_in);

		s->conn_fd = socket(AF_INET, SOCK_STREAM, 0);
	
	} else {
		fprintf(stderr, "tserver: Creating unix socket...\n");

		me_un.sun_family = AF_UNIX;

		sprintf(me_un.sun_path, "%s%d", TELE_FIFO_BASE, 
			s->display);
		
		me = (struct sockaddr *) &me_un;
		me_len = sizeof(me_un);

		s->conn_fd = socket(AF_UNIX, SOCK_STREAM, 0);
	}

	if (s->conn_fd < 0) {
		perror("tserver: socket");
		return -1;
	}

	if (bind(s->conn_fd, me, me_len) < 0) {
		perror("tserver: bind");
		close(s->conn_fd);
		return -1;
	}

	if (listen(s->conn_fd, 5) < 0) {
		perror("tserver: listen");
		close(s->conn_fd);
		return -1;
	}

	return TELE_OK;
}

int tserver_exit(TeleServer *s)
{
	close(s->conn_fd);

	if (! s->inet) {
		char filename[200];

		sprintf(filename, "%s%d", TELE_FIFO_BASE, s->display);

		unlink(filename);
	}

	return TELE_OK;
}

int tserver_check(TeleServer *s)
{
	return do_poll_event(s->conn_fd);
}

int tserver_open(TeleServer *s, TeleUser *u)
{
	struct sockaddr_un you_un;
	struct sockaddr_in you_in;

	struct sockaddr *you;
	int you_len;


	u->server = s;

	if (s->inet) {
		you = (struct sockaddr *) &you_in;
		you_len = sizeof(you_in);
	} else {
		you = (struct sockaddr *) &you_un;
		you_len = sizeof(you_un);
	}

	do {
		u->sock_fd = accept(s->conn_fd, you, &you_len);

	} while ((u->sock_fd < 0) && (errno == EINTR));

	if (u->sock_fd < 0) {
		perror("tserver: accept");
		return -1;
	}

	/* Block all pipe signals so we can detect the other end
	 * disappearing.
	 */
	signal(SIGPIPE, SIG_IGN);
	
	/* Calculate sequence counter */

	u->seq_ctr = calc_initial_seq_ctr();
	
	return TELE_OK;
}

void *tserver_new_event(TeleUser *u, TeleEvent *event, 
		        TeleEventType type, int data_size, int raw_size)
{
	event->endian = u->server->endianness;

	u->seq_ctr++;

	return do_prepare_event(event, type, data_size, raw_size,
				u->seq_ctr);
}

int tserver_poll(TeleUser *u)
{
	return do_poll_event(u->sock_fd);
}

int tserver_read(TeleUser *u, TeleEvent *event)
{
	int result = do_read_event(u->sock_fd, event);

	if (result < 0) {
		return result;
	}

	if (u->server->endianness != event->endian) {
		reverse_longwords(event);
		event->endian = TELE_REVERSE_ENDIAN;
	} else {
		event->endian = TELE_NORMAL_ENDIAN;
	}

	return result;
}

int tserver_write(TeleUser *u, TeleEvent *event)
{
	return do_write_event(u->sock_fd, event);
}

int tserver_close(TeleUser *u)
{
	close(u->sock_fd); 

	return TELE_OK;
}
