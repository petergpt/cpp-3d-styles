#!/bin/sh
set -eu
cd "$(dirname "$0")"
stage=render.$$
trap 'rm -f "$stage"' EXIT
"${CXX:-clang++}" -std=c++20 -Ofast -fno-math-errno -march=native -Wno-deprecated-ofast -DNDEBUG keepsakes.cpp -o "$stage"
mv -f "$stage" render
