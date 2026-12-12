#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
mkdir -p bin/reveal
for unit in film head hands steps atrium; do
    clang++ -std=c++20 -Wno-c++11-narrowing -DPK_MODEL_PASS -fno-strict-aliasing -O3 -ffast-math -c "reveal/$unit.cpp" -o "bin/reveal/$unit.o"
done
clang++ -std=c++20 bin/reveal/film.o bin/reveal/head.o bin/reveal/hands.o bin/reveal/steps.o bin/reveal/atrium.o -o bin/reveal/film.tmp
mv bin/reveal/film.tmp bin/reveal/film
