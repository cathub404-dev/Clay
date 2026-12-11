#!/data/data/com.termux/files/usr/bin/bash
set -e
cd "$(dirname "$0")"

clang++ -std=c++17 -O2 -Wall -Wextra \
    -Iinclude \
    src/dual_gles.cpp \
    tests/pipeline_test.cpp \
    -ldl \
    -o build/pipeline_test

echo "WoodMetal 0.10 compilado."
