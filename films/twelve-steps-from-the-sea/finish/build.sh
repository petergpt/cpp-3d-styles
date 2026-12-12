#!/bin/sh
set -eu
cd "$(dirname "$0")"
# The optical finish runs on the CPU. Only the end titles use Apple fonts.
set --
if [ "$(uname -s)" = Darwin ]; then
    set -- -mcpu=native -framework CoreGraphics -framework CoreFoundation -framework CoreText
fi
"${CXX:-clang++}" -std=c++20 -O3 -ffast-math render.cpp -o render "$@"
