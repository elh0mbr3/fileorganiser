#!/bin/bash
set -e

clang++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o organiser
echo "BUILD OK"