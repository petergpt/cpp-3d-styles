#!/bin/sh
set -eu
tmp="render.new.$$"
trap 'rm -f "$tmp"' EXIT
clang++ -O3 -ffast-math -std=c++20 -DNDEBUG return.cpp -o "$tmp"
mv -f "$tmp" render
