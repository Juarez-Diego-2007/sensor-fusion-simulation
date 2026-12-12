
/*
 * File: tasks_eval.cpp
 * Purpose: Implements evaluation, simulation scenarios,
 *          and saved simulation results.
 * Owner: Anthony Santana Ortega
 */

#include <iostream>
#include <iomanip>
#include <string>

#include "tasks.h"
#include "sensor.h"
#include "fusion.h"
#include "evaluator.h"
#include "simulation_state.h"
#include "config.h"

using namespace std;

// Shared simulation data used by all menu tasks.
LastSimulation lastSimulation{};

// Displays the measurements stored in the latest sample.
static void printMeasurements() {

    cout << fixed << setprecision(Config::OUTPUT_PRECISION);

    cout << "Scenario: "
         << lastSimulation.scenario << "\n";

    cout << "Actual distance: "
         << lastSimulation.actualDistance << " cm\n";

    cout << "Sensor 1 reading: "
         << lastSimulation.reading1 << " cm\n";

    cout << "Sensor 2 reading: "
         << lastSimulation.reading2 << " cm\n";

    cout << "Sensor 1 weight: "
         << lastSimulation.weight1 << "\n";

    cout << "Sensor 2 weight: "
         << lastSimulation.weight2 << "\n";

    if (lastSimulation.fusedAvailable) {

        cout << "Fused estimate: "
             << lastSimulation.fusedEstimate << " cm\n";
    }
}

// Evaluates the saved sensor and fusion measurements.
static void printEvaluation() {

    Evaluation evaluation(
        lastSimulation.actualDistance,
        lastSimulation.reading1,
        lastSimulation.reading2,
        lastSimulation.fusedEstimate
    );

    evaluation.printReport();
}

// Reusable function for executing a simulation scenario.
// faultOffset represents an additional Sensor 2 error in cm.
static void runScenario(
    const string& scenarioName,
    Sensor& sensor1,
    Sensor& sensor2,
    double faultOffset = 0.0
) {

    double actualDistance = Config::ACTUAL_DISTANCE_CM;

    // Generate both sensor readings.
    double reading1 =
        sensor1.generateReading(actualDistance);

    double reading2 =
        sensor2.generateReading(actualDistance);

    // Apply an artificial fault when requested.
    reading2 += faultOffset;

    double weight1 = sensor1.getWeight();
    double weight2 = sensor2.getWeight();

    // Calculate the weighted-average fused estimate.
    double fusedEstimate =
        FusionEngine::weightedAverage(
            reading1,
            weight1,
            reading2,
            weight2
        );

    // Save the complete simulation.
    lastSimulation.available = true;
    lastSimulation.scenario = scenarioName;

    lastSimulation.actualDistance = actualDistance;

    lastSimulation.reading1 = reading1;
    lastSimulation.reading2 = reading2;

    lastSimulation.weight1 = weight1;
    lastSimulation.weight2 = weight2;

    lastSimulation.fusedEstimate = fusedEstimate;
    lastSimulation.fusedAvailable = true;

    cout << fixed << setprecision(Config::OUTPUT_PRECISION);

    cout << "\n--- " << scenarioName << " Scenario ---\n";

    if (faultOffset != 0.0) {

        cout << "Sensor 2 fault offset: +"
             << faultOffset << " cm\n";
    }

    // Display measurements and evaluate accuracy.
    printMeasurements();

    cout << "\n--- Accuracy Evaluation ---\n";

    printEvaluation();

    cout << "\nSimulation results saved successfully.\n";
}

// Task 3 - Owner: Anthony
// Calculates estimation errors using the saved sample.
void calculateEstimationErrors() {

    if (!lastSimulation.available) {

        cout << "\nNo sensor readings available.\n";
        cout << "Please run option 1 first.\n";

        return;
    }

    if (!lastSimulation.fusedAvailable) {

        cout << "\nFused estimate not available.\n";
        cout << "Please run option 2 first.\n";

        return;
    }

    cout << "\n--- Estimation Errors ---\n";

    printMeasurements();
    printEvaluation();
}

// Task 4 - Owner: Anthony
// Runs a simulation using reduced measurement noise.
void runLowNoiseScenario() {

    static Sensor sensor1(
        "Sensor 1",
        Config::LOW_NOISE_1_CM,
        Config::SENSOR_1_WEIGHT,
        Config::SENSOR_1_SEED
    );

    static Sensor sensor2(
        "Sensor 2",
        Config::LOW_NOISE_2_CM,
        Config::SENSOR_2_WEIGHT,
        Config::SENSOR_2_SEED
    );

    runScenario(
        "Low Noise",
        sensor1,
        sensor2
    );
}

// Task 5 - Owner: Anthony
// Runs a simulation using increased measurement noise.
void runHighNoiseScenario() {

    static Sensor sensor1(
        "Sensor 1",
        Config::HIGH_NOISE_1_CM,
        Config::SENSOR_1_WEIGHT,
        Config::SENSOR_1_SEED
    );

    static Sensor sensor2(
        "Sensor 2",
        Config::HIGH_NOISE_2_CM,
        Config::SENSOR_2_WEIGHT,
        Config::SENSOR_2_SEED
    );

    runScenario(
        "High Noise",
        sensor1,
        sensor2
    );
}

// Task 6 - Owner: Anthony
// Simulates a faulty sensor using a 40 cm offset.
void runOutlierScenario() {

    static Sensor sensor1(
        "Sensor 1",
        Config::STANDARD_NOISE_1_CM,
        Config::SENSOR_1_WEIGHT,
        Config::SENSOR_1_SEED
    );

    static Sensor sensor2(
        "Sensor 2",
        Config::STANDARD_NOISE_2_CM,
        Config::SENSOR_2_WEIGHT,
        Config::SENSOR_2_SEED
    );

    runScenario(
        "Outlier",
        sensor1,
        sensor2,
        Config::OUTLIER_OFFSET_CM
    );
}

// Task 7 - Owner: Anthony
// Displays the latest saved simulation without
// generating new sensor measurements.
void displaySimulationResults() {

    if (!lastSimulation.available) {

        cout << "\nNo saved simulation results available.\n";

        return;
    }

    cout << "\n--- Saved Simulation Results ---\n";

    printMeasurements();

    if (!lastSimulation.fusedAvailable) {

        cout << "\nFused estimate has not yet been calculated.\n";
        cout << "Please run option 2 first.\n";

        return;
    }

    cout << "\n--- Saved Accuracy Evaluation ---\n";

    printEvaluation();
}
