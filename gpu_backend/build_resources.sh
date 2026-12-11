#!/data/data/com.termux/files/usr/bin/bash
set -e

cd "$(dirname "$0")"

clang++ -std=c++17 -O2 -Wall -Wextra \
    -Iinclude \
    src/dual_gles.cpp \
    src/resource_manager.cpp \
    tests/resource_test.cpp \
    -ldl \
    -o build/resource_test

echo "WoodMetal 0.9 compilado."
