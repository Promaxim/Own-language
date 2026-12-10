#!/usr/bin/env bash
set -e

mkdir -p ../examples/linux ../examples/windows

echo "Building Linux..."
g++ terminal.cpp -std=c++20 -lSDL3 -o ../examples/linux/app-linux

echo "Building Windows..."
zig c++ terminal.cpp -std=c++20 -target x86_64-windows-gnu \
  -Ilibs/windows/include \
  libs/windows/lib/libSDL3.dll.a \
  -o ../examples/windows/app.exe

cp libs/windows/bin/SDL3.dll ../examples/windows/

echo "Done! Binaries are in ../examples/"

