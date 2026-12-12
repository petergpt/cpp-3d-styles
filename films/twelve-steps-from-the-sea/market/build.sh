#!/bin/sh
set -eu
cd "$(dirname "$0")"
"${CXX:-clang++}" -std=c++17 -O3 -ffast-math -DNDEBUG -fno-math-errno market.cpp -o render
