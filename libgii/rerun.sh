make distclean;
cp gii/builtins.c.orig gii/builtins.c;
# I have problem with symbol collision that should not happens
./configure --prefix=/home/eric/ggbundle --disable-xwin --disable-tcp
sh giibuiltins.sh
