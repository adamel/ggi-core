make distclean;
cp gii/builtins.c.orig gii/builtins.c;
# I have problem with symbol collision that should not happens
# Also I need a way to fiind what additionnal libs libgii should
# be linked with. so for now I disable problematic modules.

./configure \
    --disable-xwin     \
    --disable-x        \
    --disable-tcp      \

sh giibuiltins.sh
