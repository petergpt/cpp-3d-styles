#!/bin/sh
set -eu
cd "$(dirname "$0")"
clang++ -std=c++20 -O3 -ffast-math -Wno-c++11-narrowing -o render descent.cpp
