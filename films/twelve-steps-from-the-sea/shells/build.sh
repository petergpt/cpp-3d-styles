#!/bin/sh
# Build the moving camera and bake the stationary tin once in world coordinates.
set -eu
cd "$(dirname "$0")"
trap 'rm -f "trace.$$" "render.$$" "light.$$.bin"' EXIT
compile_scene() {
    clang++ -std=c++20 -Ofast -fno-math-errno -march=native -Wno-deprecated-ofast -DNDEBUG "$@"
}
compile_scene -fobjc-arc -framework Metal -framework Foundation trace.mm -o "trace.$$"
compile_scene render.cpp -o "render.$$"
"./trace.$$" transport.metal "light.$$.bin" 384 1024
mv "light.$$.bin" light.bin
mv "render.$$" render
