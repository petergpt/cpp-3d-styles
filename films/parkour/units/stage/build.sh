#!/bin/sh
set -eu
cd "$(dirname "$0")"
out="./.render.$$"
trap 'rm -f "$out"' EXIT
clang++ -O3 -std=c++20 -ffast-math -Wall -Wextra -Wno-missing-braces stage.cpp -o "$out"
mv -f "$out" ./render
