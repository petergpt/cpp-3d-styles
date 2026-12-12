#!/bin/sh
set -eu
export LC_ALL=C
tmp=".render-$$"
trap 'rm -f "$tmp"' EXIT
/usr/bin/clang++ -std=c++20 -O3 -ffast-math -fno-math-errno -DNDEBUG -Wno-narrowing -Wno-deprecated-declarations -o "$tmp" main.cpp -framework CoreFoundation -framework CoreGraphics -framework CoreText
mv -f "$tmp" render
