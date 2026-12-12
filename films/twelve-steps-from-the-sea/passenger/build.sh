#!/bin/sh
set -eu
exec clang++ -std=c++20 -O3 -ffast-math -ffp-contract=fast -march=native -DNDEBUG main.cpp -o render
