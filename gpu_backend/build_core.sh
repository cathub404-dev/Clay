#!/data/data/com.termux/files/usr/bin/bash
set -e

cd "$(dirname "$0")"

mkdir -p build

clang++ -std=c++17 -O2 -Wall -Wextra \
-Iinclude \
src/dual_gles.cpp \
src/resource_manager.cpp \
src/texture_manager.cpp \
src/core.cpp \
tests/core_test.cpp \
-ldl \
-o build/woodmetal_core

echo
echo "WoodMetal 0.13 Core compilado."
