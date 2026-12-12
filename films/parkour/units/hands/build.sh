#!/bin/sh
set -eu
trap 'rm -f "render.$$.tmp"' EXIT
clang++ -std=c++20 -O3 -ffast-math -fno-math-errno -DNDEBUG hand.cpp -o "render.$$.tmp"
mv -f "render.$$.tmp" render
