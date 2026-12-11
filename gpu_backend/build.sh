#!/data/data/com.termux/files/usr/bin/bash
set -e

cd "$(dirname "$0")"
mkdir -p build

clang++ -std=c++17 -O2 -Wall -Wextra \
    -Iinclude \
    src/gpu.cpp \
    src/api.cpp \
    tests/main.cpp \
    -ldl \
    -o build/woodmetal_api

echo "WoodMetal 0.6 compilado!"
