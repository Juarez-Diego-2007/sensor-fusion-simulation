
/*
 * File: sensor.cpp
 * Purpose: Implements sensor generation and validation.
 * Owner: Diego
 */

#include "sensor.h"
#include <stdexcept>
#include <cmath>

using namespace std;

// Initializes the sensor using a fixed random seed.
Sensor::Sensor(string sensorName, double noise,
               double sensorWeight, unsigned int seed)
    : name(sensorName),
      noiseLevel(noise),
      weight(sensorWeight),
      generator(seed) {

    // Noise must be finite and nonnegative.
    if (!isfinite(noiseLevel) || noiseLevel < 0.0) {
        throw invalid_argument(
            "Sensor noise must be finite and nonnegative."
        );
    }

    // Sensor weight must be finite and positive.
    if (!isfinite(weight) || weight <= 0.0) {
        throw invalid_argument(
            "Sensor weight must be finite and positive."
        );
    }
}

// Generates a sensor reading in centimeters.
double Sensor::generateReading(double actualDistance) {

    if (!isfinite(actualDistance)) {
        throw invalid_argument(
            "Actual distance must be finite."
        );
    }

    // A sensor with zero noise returns the actual distance.
    if (noiseLevel == 0.0) {
        return actualDistance;
    }

    // Generate normally distributed random noise.
    normal_distribution<double> distribution(
        0.0, noiseLevel
    );

    double noise = distribution(generator);

    return actualDistance + noise;
}

// Returns the sensor's reliability weight.
double Sensor::getWeight() const {
    return weight;
}

// Returns the sensor's name.
string Sensor::getName() const {
    return name;
}
