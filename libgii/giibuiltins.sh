##############################################################################
##                                                                           #
## Prepare a module to be part of a bundle                                   #
##                                                                           #
## - create a config.h redefining exported symbols                           #
## - add the new symbol to the bundle symbol list                            #
## - make clean                                                              #
##                                                                           #
##############################################################################
prepareModule() {
    local _path=$1
    local _name=$2
    local _base=$3
    local _builtins=$4
    local _prefix=$5
    
    echo "#include \"${_base}/config.h\"" > ${_path}/config.h
    for i in `cat ${_path}/EXPSYMS`; do
	nn=${_prefix}${COUNT}
	echo "#define ${i} ${nn}" >> ${_path}/config.h
	echo "  { \"${i}_${_name}\", ${nn} }," >> ${_builtins}
	echo "-K ${nn}" >> ${_path}/KEEPSYMBOL
	COUNT=$((COUNT+1))
    done
}



makeStaticBundle() {
    local _cwd
    local _name=$1
    local _libdeps=$2
    shift; shift;
    local _modules=$*
    
    local _destination=`pwd`/bundle.${_name}
    local _builtins=${_destination}/builtins.c
    local _objs=${_destination}/objects
    local _bundleobj=${_destination}/bundle.o
    local _prefix=_ggbi__
    
    local _path
    
    echo building bundle ${_name}...

    if [ -e ${_destination} ]; then
	echo ${_destination} must not exist
	exit 0
    fi
    mkdir -p ${_destination}
    
    cat > ${_builtins} <<EOF

static struct gg_symbol _${_name}_builtins[] = {
EOF

    echo packaging modules...
    for _path in ${_modules}; do
	echo packaging ${_path}...
	rm -f ${_path}/KEEPSYMBOL ${_path}/config.h _bundle.o bundle.o
	touch KEEPSYMBOL
	prepareModule ${_path} `basename ${_path}` ${BASEDIR} \
	              ${_builtins} ${_prefix}
	cd ${_path}
	make clean; make > /dev/null
	# gather .o into bundle.o and export only requried symbols
	ld -r -o _bundle.o *.o
	objcopy -x `cat KEEPSYMBOL` _bundle.o bundle.o 
	echo ${_path}/bundle.o >> ${_objs}
	cd ${BASEDIR}
    done
    cat >> ${_builtins} <<EOF
  { NULL, NULL }
};

void _${_name}Install(void) {
	ggAddSymtable("${_name}", _${_name}_builtins);
}

void _${_name}Uninstall(void) {
	ggDelSymtable("${_name}");
}
EOF
    
    echo making builtin bundle...
    ld -o ${_bundleobj} -r `cat ${_objs}` # ${_libdeps}
    echo done
}

# global
COUNT=0

# First, build the libraries once
BASEDIR=`pwd`
rm -rf bundle.*
cd gg; make; cd ${BASEDIR} 
cd gii; make; cd ${BASEDIR} 


#ALL=""
#for I in  null file tcp stdin x mouse linux_mouse spaceorb; do
#    ALL="${ALL} input/${I}"
#done
#for I in  mouse keytrans save tcp; do
#    ALL="${ALL} filter/${I}"
#done
#makeStaticBundle gii gii/libgii.la ${ALL}

# Build static bundles
ALL=""
for I in  null file tcp stdin x mouse linux_mouse spaceorb; do
    ALL="${ALL} input/${I}"
done
makeStaticBundle inputs gii/libgii.la ${ALL}

ALL=""
for I in  mouse keytrans save tcp; do
    ALL="${ALL} filter/${I}"
done
makeStaticBundle filters gii/libgii.la ${ALL}

# Write new builtins.c

if [ ! -f gii/builtins.c.orig ]; then
    cp gii/builtins.c gii/builtins.c.orig
fi

cat > gii/builtins.c <<EOF
#include "config.h"
#include <ggi/gg.h>
EOF

cat bundle.filters/builtins.c  bundle.inputs/builtins.c >> gii/builtins.c

cat >> gii/builtins.c <<EOF
void _giiInitBuiltins(void) {
    _filtersInstall();
    _inputsInstall();
}

void _${name}ExitBuiltins(void) {
    _filtersUninstall();
    _inputsUninstall();
}

EOF

# Rebuild libgii
