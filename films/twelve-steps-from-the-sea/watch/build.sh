#!/bin/sh
set -eu
cd "$(dirname "$0")"
trap 'rm -f "render.$$"' EXIT
clang++ -std=c++20 -O3 -ffast-math -ffp-contract=fast -DNDEBUG -Wno-deprecated-declarations -fobjc-arc main.cpp reflection.mm -framework CoreGraphics -framework CoreText -framework CoreFoundation -framework Foundation -framework Metal -o "render.$$"
mv "render.$$" render
