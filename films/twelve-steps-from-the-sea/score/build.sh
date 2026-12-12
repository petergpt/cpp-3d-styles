#!/bin/sh
set -eu
cd "$(dirname "$0")"
TMPDIR="$(mktemp -d "$PWD/.build.XXXXXX")"
export TMPDIR
trap 'rm -rf -- "$TMPDIR"' EXIT
"${CXX:-clang++}" -std=c++17 -O3 -ffp-contract=fast -Wall -Wextra -Wpedantic -DNDEBUG render.cpp -o render
if [ "${METER:-0}" = 1 ]; then
    "${CXX:-clang++}" -std=c++17 -O3 -Wall -Wextra -Wpedantic check.cpp -o check
fi
