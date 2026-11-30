
/*
 * File: sensor.cpp
 * Purpose: Implements sensor initialization and noisy reading generation.
 * Owner: Diego
 */

#include "sensor.h"
#include <stdexcept>
#include <random>

// Task 1 - Owner: Diego
// Initializes the sensor and validates its noise level and weight.
Sensor::Sensor(string sensorName, double noise, double sensorWeight)
    : name(sensorName),
      noiseLevel(noise),
      weight(sensorWeight),
      generator(random_device{}()) {

    if (noiseLevel < 0 || weight <= 0) {
        throw invalid_argument("Noise must be nonnegative and weight must be positive.");
    }
}

// Task 1 - Owner: Diego
// Generates a noisy reading based on the actual distance.
double Sensor::generateReading(double actualDistance) {

    normal_distribution<double> distribution(0.0, noiseLevel);

    double randomNoise = distribution(generator);

    return actualDistance + randomNoise;
}

// Task 1 - Owner: Diego
// Returns the sensor's weight.
double Sensor::getWeight() const {
    return weight;
}

// Task 1 - Owner: Diego
// Returns the sensor's name.
string Sensor::getName() const {
    return name;
}
