#!/bin/sh
set -eu
cd "$(dirname "$0")"
out="render.$$.tmp"
trap 'rm -f "$out"' EXIT
clang++ -std=c++20 -O3 -ffast-math -Wall -Wextra -Wno-unused-parameter main.cpp -o "$out"
mv -f "$out" render
