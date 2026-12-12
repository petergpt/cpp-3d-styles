#!/bin/sh
set -eu
cd "$(dirname "$0")"
clang++ -O3 -std=c++20 -ffast-math -Wall -Wextra -o render.new render.cpp
mv render.new render
