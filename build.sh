#!/usr/bin/env bash
set -e
mkdir -p build
cd build
cmake ..
cmake --build . --config Release
echo "Build complete. Run './build/printer_app'"
