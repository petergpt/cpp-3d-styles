#!/bin/sh
set -eu
cd "$(dirname "$0")"
mkdir -p bin
clang++ -std=c++20 -O2 tests/motion.cpp -o bin/test-motion
clang++ -std=c++20 -O2 units/hands/check.cpp -o bin/test-hands
bin/test-motion
bin/test-hands
