#!/bin/sh
set -eu
cd "$(dirname "$0")"
trap 'rm -f "render.$$"' EXIT
clang++ -std=c++20 -O3 -ffast-math -ffp-contract=fast -DNDEBUG -fobjc-arc main.mm -framework Foundation -framework Metal -o "render.$$"
mv "render.$$" render
