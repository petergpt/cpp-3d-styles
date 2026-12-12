#!/bin/sh
set -eu
cd "$(dirname "$0")"
set --
if [ "$(uname -s)" = Darwin ]; then set -- -mcpu=native; fi
"${CXX:-clang++}" -O3 -std=c++20 "$@" -ffast-math -DNDEBUG render.cpp -o render.new
mv -f render.new render
