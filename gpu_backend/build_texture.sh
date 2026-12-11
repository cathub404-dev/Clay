#!/data/data/com.termux/files/usr/bin/bash
set -e

cd "$(dirname "$0")"

clang++ -std=c++17 -O2 -Wall -Wextra \
-Iinclude \
src/dual_gles.cpp \
src/texture_manager.cpp \
tests/texture_test.cpp \
-ldl \
-o build/texture_test

echo "WoodMetal 0.11 compilado."
