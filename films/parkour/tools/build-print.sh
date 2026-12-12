#!/bin/sh
set -eu
mkdir -p bin
for shot in print body; do
 clang++ -O3 -ffast-math -std=c++20 -fno-strict-aliasing -Wall -Wno-unused-variable -o "bin/$shot.new" "src/$shot.cpp"
 mv "bin/$shot.new" "bin/$shot"
done
