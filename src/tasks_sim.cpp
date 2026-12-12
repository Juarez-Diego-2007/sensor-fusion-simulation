
/*
 * File: tasks_sim.cpp
 * Purpose: Implements sensor generation and fusion tasks.
 * Owner: Diego
 */

#include <iostream>
#include <iomanip>

#include "tasks.h"
#include "sensor.h"
#include "fusion.h"
#include "simulation_state.h"
#include "config.h"

using namespace std;

// Task 1 - Generate and save two sensor readings.
void generateSensorReadings() {

    // Static sensors keep their random-number generator
    // state between calls while remaining reproducible.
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

    double actualDistance = Config::ACTUAL_DISTANCE_CM;

    // Generate individual sensor measurements.
    double reading1 = sensor1.generateReading(actualDistance);
    double reading2 = sensor2.generateReading(actualDistance);

    // Save the latest simulation.
    lastSimulation.available = true;
    lastSimulation.scenario = "Standard";
    lastSimulation.actualDistance = actualDistance;

    lastSimulation.reading1 = reading1;
    lastSimulation.reading2 = reading2;

    lastSimulation.weight1 = sensor1.getWeight();
    lastSimulation.weight2 = sensor2.getWeight();

    // A new sample requires a new fusion calculation.
    lastSimulation.fusedEstimate = 0.0;
    lastSimulation.fusedAvailable = false;

    cout << fixed << setprecision(Config::OUTPUT_PRECISION);

    cout << "\n--- Sensor Readings ---\n";

    cout << "Actual distance: "
         << actualDistance << " cm\n";

    cout << "Sensor 1 reading: "
         << reading1 << " cm\n";

    cout << "Sensor 2 reading: "
         << reading2 << " cm\n";

    cout << "Sensor 1 weight: "
         << lastSimulation.weight1 << "\n";

    cout << "Sensor 2 weight: "
         << lastSimulation.weight2 << "\n";

    cout << "Sensor readings saved successfully.\n";
}

// Task 2 - Calculate fusion using the saved readings.
void calculateFusedEstimate() {

    // Ensure readings have already been generated.
    if (!lastSimulation.available) {

        cout << "\nNo sensor readings available.\n";
        cout << "Please run option 1 first.\n";

        return;
    }

    // Calculate the weighted-average fused estimate.
    lastSimulation.fusedEstimate =
        FusionEngine::weightedAverage(
            lastSimulation.reading1,
            lastSimulation.weight1,
            lastSimulation.reading2,
            lastSimulation.weight2
        );

    lastSimulation.fusedAvailable = true;

    cout << fixed << setprecision(Config::OUTPUT_PRECISION);

    cout << "\n--- Weighted-Average Fusion ---\n";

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

    cout << "Fused estimate: "
         << lastSimulation.fusedEstimate << " cm\n";

    cout << "Fused estimate saved successfully.\n";
}
