check_PROGRAMS = demo filter mhub xsendbut

INCLUDES = -I$(top_srcdir)/include -I$(top_builddir)/include

DEPS = ../libgii.la
demo_LDADD = $(DEPS)
filter_LDADD = $(DEPS)
mhub_LDADD = $(DEPS)

xsendbut_INCLUDES = ${X_CFLAGS}
xsendbut_LDADD = ${X_LIBS} -lX11
