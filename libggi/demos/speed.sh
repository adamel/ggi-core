#!/bin/sh

echo "LibGGI regression test"

echo
echo "memory target at 8bpp:"
GGI_DISPLAY="memory" ./speed -c -b --all 8 2>&1 | grep -v "passed.$"

echo
echo "memory target at 16bpp:"
GGI_DISPLAY="memory" ./speed -c -b --all 16 2>&1 | grep -v "passed.$"

echo
echo "memory target at 24bpp:"
GGI_DISPLAY="memory" ./speed -c -b --all 24 2>&1 | grep -v "passed.$"
