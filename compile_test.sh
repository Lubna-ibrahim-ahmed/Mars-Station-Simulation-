#!/bin/bash

echo "================================"
echo "Compiling Data Structure Tests..."
echo "================================"

# Compile the test file with all necessary dependencies
g++ -std=c++11 -Wall -Wextra -o ds_test \
    DS_Test.cpp \
    Mission.cpp \
    Rover.cpp

# Check if compilation succeeded
if [ $? -eq 0 ]; then
    echo ""
    echo "âœ… Compilation successful!"
    echo ""
    echo "To run the tests:"
    echo "  ./ds_test"
    echo ""
else
    echo ""
    echo "âŒ Compilation failed!"
    echo "Please check the error messages above."
    exit 1
fi
