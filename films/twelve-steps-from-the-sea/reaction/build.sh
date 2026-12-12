#!/bin/sh
set -eu
cd "$(dirname "$0")"
${CXX:-clang++} -std=c++20 -O3 -ffast-math -ffp-contract=fast -DNDEBUG -Wno-deprecated-declarations main.cpp -framework CoreGraphics -framework CoreText -framework CoreFoundation -o render
