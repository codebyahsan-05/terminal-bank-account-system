#!/bin/bash
# Build script for Bank Account System - Static Linking
# Creates a portable Linux executable

echo "Building statically linked executable..."
echo

# Check if g++ is available
if ! command -v g++ &> /dev/null; then
    echo "ERROR: g++ not found! Please install g++."
    exit 1
fi

# Compile with static linking and optimizations
# Flags: -std=c++17 (C++17 standard), -Wall -Wextra -pedantic (warnings),
#        -O3 (optimization), -static (static linking)
g++ -std=c++17 -Wall -Wextra -pedantic -O3 -static -static-libgcc -static-libstdc++ -o bank-account-system-static main.cpp

if [ $? -eq 0 ]; then
    echo
    echo "========================================"
    echo "Build successful!"
    echo "========================================"
    echo
    echo "Created: bank-account-system-static"
    echo
    echo "This executable is fully portable and can be run on any Linux machine"
    echo "without requiring any additional libraries."
    echo
else
    echo
    echo "========================================"
    echo "Build failed!"
    echo "========================================"
    echo
    exit 1
fi


