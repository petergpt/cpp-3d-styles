set -eu
clang++ -O3 -ffast-math -mcpu=native -std=c++20 render.cpp -o render.new -framework CoreText -framework CoreGraphics -framework CoreFoundation
mv -f render.new render
