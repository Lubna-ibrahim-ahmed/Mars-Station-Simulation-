#!/bin/bash

echo "================================"
echo "Compiling Mars Simulation..."
echo "================================"

# Compile all source files
g++ -std=c++11 -Wall -Wextra -o simulation \
    main.cpp \
    MarsStation.cpp \
    Mission.cpp \
    Rover.cpp \
    Request.cpp

# Check if compilation succeeded
if [ $? -eq 0 ]; then
    echo ""
    echo "✅ Compilation successful!"
    echo ""
    echo "To run the simulation:"
    echo "  ./simulation"
    echo ""
    echo "Sample files provided:"
    echo "  - input.txt (sample input)"
    echo "  - expected_output.txt (expected result)"
    echo ""
else
    echo ""
    echo "❌ Compilation failed!"
    echo "Please check the error messages above."
    exit 1
fi
