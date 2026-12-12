
#!/usr/bin/env bash

# run_tests.sh
# Compiles and runs the C++ automated tests.

set -e

# Move to the root project directory.
cd "$(dirname "$0")/.."

# Create a temporary directory for testing files.
BUILD_DIR=$(mktemp -d)

# Remove temporary files when testing finishes.
trap 'rm -rf "$BUILD_DIR"' EXIT

echo "======================================"
echo " COMPILING SENSOR-FUSION SIMULATION"
echo "======================================"

# Compile the main C++ application.
g++ -std=c++17 -Wall -Wextra -pedantic \
    src/main.cpp \
    src/sensor.cpp \
    src/fusion.cpp \
    src/tasks_sim.cpp \
    src/evaluator.cpp \
    src/tasks_eval.cpp \
    -o "$BUILD_DIR/sensor_fusion"

echo "Simulation compilation successful."
echo ""

echo "======================================"
echo " COMPILING AUTOMATED C++ TESTS"
echo "======================================"

# Compile the C++ testing program.
g++ -std=c++17 -Wall -Wextra -pedantic \
    tests/test_simulation.cpp \
    -o "$BUILD_DIR/test_simulation"

echo "Test compilation successful."
echo ""

echo "======================================"
echo " RUNNING AUTOMATED C++ TESTS"
echo "======================================"

# Run tests from the temporary build directory.
cd "$BUILD_DIR"

# Prevent tests from hanging indefinitely.
if command -v timeout >/dev/null 2>&1; then
    timeout 60s ./test_simulation
else
    ./test_simulation
fi

echo ""
echo "Testing completed successfully."
