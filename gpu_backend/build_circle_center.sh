#!/data/data/com.termux/files/usr/bin/bash
set -e
cd "$(dirname "$0")"

clang++ -std=c++17 -O2 -Wall -Wextra \
-Iinclude \
src/dual_gles.cpp \
tests/center_circle.cpp \
-ldl \
-o build/center_circle

echo "Center Circle compilado."
