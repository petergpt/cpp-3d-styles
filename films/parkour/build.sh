#!/bin/sh
# From a fresh copy, build the independent native render units and the print camera.
set -eu
cd "$(dirname "$0")"
for unit in atrium descent crossing return stage finale actionhead hands
do
    printf 'Building %s\n' "$unit"
    (cd "units/$unit" && sh build.sh)
done
printf 'Building print camera and body rig\n'
sh tools/build-print.sh
printf 'Ready. Run sh test.sh to check the rig.\n'
