#!/bin/sh
# One compressed listening print; no full uncompressed audio is stored.
set -eu
cd "$(dirname "$0")"
METER=1 sh build.sh
duration=$(./check --duration)
unset SCORE_STEM
./render "$duration" | ffmpeg -hide_banner -loglevel error -nostdin -y     -threads 1 -filter_threads 1 -f f32le -ar 48000 -ac 2 -i pipe:0     -af volume=1.50dB -c:a aac -b:a 256k -threads 1 -movflags +faststart     -metadata "title=Twelve Steps from the Sea - Quiet Soundstage Mix"     "Twelve Steps - clean mix.m4a"
