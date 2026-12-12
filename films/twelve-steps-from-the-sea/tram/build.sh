#!/bin/sh
set -eu
exec clang++ -std=c++20 -O3 -ffast-math -ffp-contract=fast -march=native -DNDEBUG main.cpp raster.cpp shade.cpp optics.cpp world.cpp details.cpp old.cpp props.cpp people.cpp props2.cpp type.cpp -framework CoreText -framework CoreFoundation -framework CoreGraphics -o render
