#!/bin/sh
# Build and run the host test suite.
set -e
cd "$(dirname "$0")/.."
mkdir -p build
c++ -std=c++17 -O2 -Wall -Wextra -Wno-unused-parameter -Wno-unused-function -o build/tests tests/tests.cpp
./build/tests "$@"
