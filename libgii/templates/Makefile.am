@gii_conffile@:: libgii.conf.templ
	cat libgii.conf.templ | sed -e "s|CONFDIR|@ggi_confdir@|g" -e "s|GIIDIR|$(libdir)/ggi/input|g" -e "s|DLLEXT|@DLLEXT@|g" >@gii_conffile@

giiconfdatadir = @gii_confdir@
giiconfdata_DATA = @gii_conffile@

BUILT_SOURCES = @gii_conffile@
