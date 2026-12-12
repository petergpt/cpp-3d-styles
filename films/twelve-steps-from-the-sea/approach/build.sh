#!/bin/sh
set -eu
clang++ -O3 -std=c++17 -ffast-math -DNDEBUG -mcpu=native -Wno-c++11-narrowing render.cpp -framework CoreText -framework CoreFoundation -framework CoreGraphics -o render
