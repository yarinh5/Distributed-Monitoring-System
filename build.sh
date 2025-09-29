#!/bin/bash

echo "Building Distributed Monitoring System..."

# Create build directory
mkdir -p build
cd build

# Configure with CMake
echo "Configuring with CMake..."
cmake .. -DCMAKE_BUILD_TYPE=Release

# Build
echo "Building..."
cmake --build . --parallel

if [ $? -eq 0 ]; then
    echo "Build successful!"
    echo ""
    echo "Executables:"
    echo "  - collector"
    echo "  - agent"
    echo "  - monitoring_tests"
    echo ""
    echo "To run tests:"
    echo "  ./monitoring_tests"
else
    echo "Build failed!"
    exit 1
fi

cd ..

