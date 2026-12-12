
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
    // Initializes a sensor with its name, noise in cm,
    // reliability weight, and fixed random seed.
    Sensor(string sensorName, double noise,
           double sensorWeight, unsigned int seed);

    // Generates a noisy reading in centimeters
    // using the actual distance in centimeters.
    double generateReading(double actualDistance);

    // Returns the sensor's dimensionless weight.
    double getWeight() const;

    // Returns the sensor's name.
    string getName() const;
};

#endif
