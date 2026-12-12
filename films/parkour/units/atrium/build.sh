#!/bin/sh
set -eu
cd "$(dirname "$0")"
bin=./.atrium-$$
trap 'rm -f "$bin"' EXIT
clang++ -std=c++20 -O3 -ffp-contract=fast -DNDEBUG -Wall -Wextra atrium.cpp -o "$bin"
mv -f "$bin" ./render
