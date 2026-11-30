
/*
 * File: sensor.h
 * Purpose: Declares the Sensor class and its public interface.
 * Owner: Diego
 */

#ifndef SENSOR_H
#define SENSOR_H

#include <string>
#include <random>

using namespace std;

class Sensor {
private:
    string name;
    double noiseLevel;
    double weight;

    mt19937 generator;

public:
    // Task 1 - Owner: Diego
    // Initializes the sensor with its name, noise level, and weight.
    Sensor(string sensorName, double noise, double sensorWeight);

    // Task 1 - Owner: Diego
    // Generates a noisy reading based on the actual distance.
    double generateReading(double actualDistance);

    // Task 1 - Owner: Diego
    // Returns the sensor's weight.
    double getWeight() const;

    // Task 1 - Owner: Diego
    // Returns the sensor's name.
    string getName() const;
};

#endif
