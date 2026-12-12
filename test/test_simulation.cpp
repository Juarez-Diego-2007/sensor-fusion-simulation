
// test_simulation.cpp
// Automated tests for the Sensor-Fusion Simulation.

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <regex>
#include <optional>
#include <stdexcept>

#include "../src/config.h"

using namespace std;

// Allow for rounding in displayed measurements.
constexpr double TOLERANCE = 0.02;

int passed = 0;
int failed = 0;

// Display whether a test passed or failed.
void check(const string& testName, bool condition) {

    if (condition) {
        cout << "[PASS] " << testName << endl;
        passed++;
    }
    else {
        cout << "[FAIL] " << testName << endl;
        failed++;
    }
}

// Run the simulation using predefined menu inputs.
string runProgram(const string& inputs) {

    ofstream inputFile("test_input.txt");

    if (!inputFile) {
        throw runtime_error("Could not create test input.");
    }

    inputFile << inputs;
    inputFile.close();

    int status = system(
        "./sensor_fusion < test_input.txt > test_output.txt 2>&1"
    );

    if (status != 0) {
        throw runtime_error("Simulation execution failed.");
    }

    ifstream outputFile("test_output.txt");

    if (!outputFile) {
        throw runtime_error("Could not read simulation output.");
    }

    stringstream output;
    output << outputFile.rdbuf();

    return output.str();
}

// Extract a measurement or error from the console output.
optional<double> extractValue(
    const string& output,
    const string& label,
    bool errorValue = false
) {

    istringstream stream(output);
    string line;

    regex labelPattern(label, regex::icase);

    regex numberPattern(
        R"((-?[0-9]+(?:\.[0-9]+)?)\s*cm\b)",
        regex::icase
    );

    regex errorPattern("error", regex::icase);
    regex parameterPattern("noise|weight", regex::icase);

    optional<double> value;

    while (getline(stream, line)) {

        if (!regex_search(line, labelPattern)) {
            continue;
        }

        bool containsError =
            regex_search(line, errorPattern);

        if (errorValue && !containsError) {
            continue;
        }

        if (!errorValue && containsError) {
            continue;
        }

        if (!errorValue &&
            regex_search(line, parameterPattern)) {
            continue;
        }

        smatch match;

        if (regex_search(line, match, numberPattern)) {
            value = stod(match[1].str());
        }
    }

    return value;
}

// Compare decimal values while allowing output rounding.
bool approximatelyEqual(
    optional<double> value,
    double expected
) {

    return value.has_value() &&
           abs(value.value() - expected) <= TOLERANCE;
}

// Check for warnings or invalid input messages.
bool containsWarning(const string& output) {

    regex warningPattern(
        "invalid|no saved|not available|"
        "not yet|first|please run|"
        "must generate|no simulation|"
        "no sensor readings|cannot",
        regex::icase
    );

    return regex_search(output, warningPattern);
}

// Test sensor readings, fusion, and absolute errors.
void testScenario(
    const string& scenarioName,
    const string& inputs
) {

    cout << endl;
    cout << "--- " << scenarioName << " ---" << endl;

    string output = runProgram(inputs);

    auto sensor1 = extractValue(
        output, R"(sensor\s*1\b)"
    );

    auto sensor2 = extractValue(
        output, R"(sensor\s*2\b)"
    );

    auto fused = extractValue(
        output, "fused|fusion"
    );

    auto error1 = extractValue(
        output, R"(sensor\s*1\b)", true
    );

    auto error2 = extractValue(
        output, R"(sensor\s*2\b)", true
    );

    auto fusedError = extractValue(
        output, "fused|fusion", true
    );

    // Verify that all measurements are available.
    bool measurementsAvailable =
        sensor1.has_value() &&
        sensor2.has_value() &&
        fused.has_value();

    check(
        scenarioName + ": Measurements available",
        measurementsAvailable
    );

    if (!measurementsAvailable) {

        cout << "Could not identify all measurements." << endl;
        cout << output << endl;

        return;
    }

    // Calculate the expected weighted-average fusion.
    double expectedFusion =
        (
            sensor1.value() * Config::SENSOR_1_WEIGHT +
            sensor2.value() * Config::SENSOR_2_WEIGHT
        ) /
        (
            Config::SENSOR_1_WEIGHT +
            Config::SENSOR_2_WEIGHT
        );

    check(
        scenarioName + ": Fusion calculation",
        approximatelyEqual(fused, expectedFusion)
    );

    // Calculate expected absolute errors.
    double expectedError1 =
        abs(Config::ACTUAL_DISTANCE_CM - sensor1.value());

    double expectedError2 =
        abs(Config::ACTUAL_DISTANCE_CM - sensor2.value());

    double expectedFusedError =
        abs(Config::ACTUAL_DISTANCE_CM - fused.value());

    check(
        scenarioName + ": Sensor 1 error",
        approximatelyEqual(error1, expectedError1)
    );

    check(
        scenarioName + ": Sensor 2 error",
        approximatelyEqual(error2, expectedError2)
    );

    check(
        scenarioName + ": Fused error",
        approximatelyEqual(fusedError, expectedFusedError)
    );

    // Display the recorded measurements.
    cout << "Sensor 1: " << sensor1.value() << " cm" << endl;
    cout << "Sensor 2: " << sensor2.value() << " cm" << endl;
    cout << "Fused: " << fused.value() << " cm" << endl;
}

// Main automated testing function.
int main() {

    cout << "======================================" << endl;
    cout << " SENSOR-FUSION AUTOMATED TESTS" << endl;
    cout << "======================================" << endl;

    try {

        // Test normal simulation workflow.
        testScenario(
            "Standard scenario",
            "1\n2\n3\n0\n"
        );

        // Test low-noise scenario.
        testScenario(
            "Low-noise scenario",
            "4\n0\n"
        );

        // Test high-noise scenario.
        testScenario(
            "High-noise scenario",
            "5\n0\n"
        );

        // Test sensor fault scenario.
        testScenario(
            "Outlier scenario",
            "6\n0\n"
        );

        cout << endl;
        cout << "--- Edge Case Tests ---" << endl;

        // Fusion before generating readings.
        check(
            "Fusion without sensor readings",
            containsWarning(runProgram("2\n0\n"))
        );

        // Evaluation before calculating fusion.
        check(
            "Evaluation without fused estimate",
            containsWarning(runProgram("1\n3\n0\n"))
        );

        // Display results before running a simulation.
        check(
            "Missing saved simulation",
            containsWarning(runProgram("7\n0\n"))
        );

        // Invalid numeric input.
        check(
            "Invalid numerical input",
            containsWarning(runProgram("99\n0\n"))
        );

        // Invalid text input.
        check(
            "Invalid text input",
            containsWarning(runProgram("hello\n0\n"))
        );

        cout << endl;
        cout << "--- Reproducibility Test ---" << endl;

        // Run identical simulations twice.
        string firstRun = runProgram(
            "1\n2\n3\n4\n5\n6\n0\n"
        );

        string secondRun = runProgram(
            "1\n2\n3\n4\n5\n6\n0\n"
        );

        // Fixed random seeds should produce identical outputs.
        check(
            "Reproducible simulation results",
            firstRun == secondRun
        );

        cout << endl;
        cout << "--- Program Termination ---" << endl;

        // runProgram throws an exception if execution fails.
        runProgram("0\n");

        check(
            "Successful program termination",
            true
        );
    }
    catch (const exception& error) {

        cout << "[FAIL] " << error.what() << endl;
        failed++;
    }

    // Display the final testing summary.
    cout << endl;
    cout << "======================================" << endl;
    cout << " TEST SUMMARY" << endl;
    cout << "======================================" << endl;

    cout << "Passed: " << passed << endl;
    cout << "Failed: " << failed << endl;
    cout << "Total:  " << passed + failed << endl;

    if (failed == 0) {

        cout << "All automated tests passed." << endl;
        return 0;
    }

    cout << "Some automated tests failed." << endl;

    return 1;
}
