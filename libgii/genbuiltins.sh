prepareModule() {
    local _path=$1
    local _name=$2
    local _base=$3
    local _symbols=$4
    local _builtins=$5
    local _prefix=$6
    
    echo "#include \"${_base}/config.h\"" > ${_path}/config.h
    for i in `cat ${_path}/EXPSYMS`; do
	nn=${_prefix}${COUNT}
	# define to rename symbol
	echo "#define ${i} ${nn}" >> ${_path}/config.h
	# add the symbol entry in our symtable
	echo "  { \"${i}_${_name}\", &${nn} }," >> ${_builtins}
	# declare the symbol as void *
	echo "extern void * ${nn};" >> ${_symbols}
	# keep this symmbol on partial link
	#echo "-K ${nn}" >> ${_path}/KEEPSYMBOL
	COUNT=$((COUNT+1))
    done
}

makeStaticBundle() {
    local _cwd
    local _destination=$1
    local _name=$2
    local _libdeps=$3
    shift; shift; shift;
    local _modules=$*
    
    local _builtins=${_destination}/builtins.${_name}.c
    local _symbols=${_destination}/symbols.${_name}
    local _objs=${_destination}/objects.${_name}
    local _bundleobj=${_destination}/bundle.${_name}.o
    local _archives=${_destination}/archives.${_name}
    local _prefix=_ggbi__
    
    local _path
    
    echo building bundle ${_name}...
    COUNT=`cat ${_destination}/COUNT`
    cat > ${_builtins} <<EOF

static struct gg_symbol _${_name}_builtins[] = {
EOF

    echo packaging modules...
    for _path in ${_modules}; do
	echo packaging ${_path}...
        # cleanup
	#rm -f ${_path}/KEEPSYMBOL ${_path}/config.h
	#touch KEEPSYMBOL
	# process module
	prepareModule ${_path} `basename ${_path}` ${BASEDIR} \
	    ${_symbols} ${_builtins} ${_prefix}
	cd ${_path}
	# build
	###make clean; make > /dev/null
	###for I in `ls *.la`; do echo ${_path}/${I} >> ${_archives}; done
	# gather .o into bundle.o and export only requried symbols
	#ld -r -o _bundle.o *.o
	# Here I want to hide all other symbols....
	#objcopy -x `cat KEEPSYMBOL` _bundle.o bundle.o 
	#cp _bundle.o bundle.o 
	# list this into the bundle objects list
	#echo ${_path}/bundle.o >> ${_objs}
	cd ${BASEDIR}
    done
    cat >> ${_builtins} <<EOF
  { NULL, NULL }
};

EOF
    
    #echo making builtin bundle...
    #ld -o ${_bundleobj} -r `cat ${_objs}` # ${_libdeps}
    echo done
    echo ${COUNT} > ${_destination}/COUNT
}


BASEDIR=`pwd`
BDIR=$1

# Clean up all builtin framework files
# XXX This does not really belong to here
rm filter/*/config.h input/*/config.h # filter/*/KEEPSYMBOL input/*/KEEPSYMBOL

# Prepare all 
#mkdir ${BDIR}
echo 0 > ${BDIR}/COUNT
ST=""
for T in ${BDIR}/*.conf; do
    makeStaticBundle ${BDIR} `basename ${T} .conf` gii/libgii.la `cat ${T}`
    ST="${ST} `basename ${T} .conf`"
done;

# Write new builtins.c

cat > ${BDIR}/giibuiltins.c <<EOF
#include "config.h"
#include <ggi/gg.h>

EOF

cat ${BDIR}/symbols.* >> ${BDIR}/giibuiltins.c
cat ${BDIR}/builtins.*.c >> ${BDIR}/giibuiltins.c

cat >> ${BDIR}/giibuiltins.c <<EOF
void _giiInitBuiltins(void) {
EOF
for T in ${ST}; do
    echo "  ggAddSymtable(\"${T}\", _${T}_builtins);" >> ${BDIR}/giibuiltins.c
done

cat >> ${BDIR}/giibuiltins.c <<EOF
}

void _giiExitBuiltins(void) {
EOF
for T in ${ST}; do
    echo "  ggDelSymtable(\"${T}\");" >> ${BDIR}/giibuiltins.c
done

cat >> ${BDIR}/giibuiltins.c <<EOF
}
EOF

#echo building new builtins.a
#gcc -I. -Iinclude -c -o giibundle/giibuiltins.o -c giibundle/giibuiltins.c
#
#/bin/sh ./libtool --mode=link gcc -static -g -O2 -D_REENTRANT -D_THREAD_SAFE -DDEBUG -g -o giibundle/giibuiltins.a `cat giibundle/archives.*`
