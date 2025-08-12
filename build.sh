#!/bin/bash

mkdir -p build
cd build
cmake ..
make

echo "Build complete. Run the program with: ./chat -i <IPv4> -p <port>"
