### compile selected modules as one big .o file

# Create a special config.h in the module build dir that renames
# GIIdlinit

if [ ! -f gii/libgii.la ]; then 
    echo run configure and make first
    exit 0;
fi

prepareGIIModule() {
    _path=$1
    _name=$2
    _base=$3

    cat > ${_path}/config.h <<EOF
#include "${_base}/config.h"
#define GIIdlinit GIIdlinit_${_name}
EOF
    echo GIIdlinit_${_name} >> KEEP
}

# partial link of all selected modules objects into one big object.
makeGIIModules() {
    _pathes=$1
    local _objs=""
    
    for i in ${_pathes}; do
	echo adding $i...
	_objs="${_objs} `ls ${i}/*.o`"
    done;
    ld -r -o giimodules.o ${_objs}
    ld -shared -o giimodules.so giimodules.o --retain-symbols-file KEEP
}

ALL="filter/keytrans filter/mouse filter/save  filter/tcp"
rm -f KEEP
for I in $ALL; do
    echo preparing $I
    prepareGIIModule $I `basename $I` ../..
done

echo building modules
cd filter && make clean > /dev/null && make > /dev/null && cd ..

makeGIIModules "$ALL"

echo testing if the modules are there
./demos/bundle ./giimodules.so GIIdlinit_mouse GIIdlinit_keytrans GIIdlinit_save GIIdlinit_tcp
