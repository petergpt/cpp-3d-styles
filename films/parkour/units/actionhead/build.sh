#!/bin/sh
set -eu
output="render.new.$$"
trap 'rm -f "$output"' EXIT
clang++ -std=c++20 -O3 -ffast-math -Wall -Wextra -Wno-unused-parameter render.cpp -o "$output"
mv -f "$output" render
