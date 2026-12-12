
// config.h
// Stores the constants and parameters used in the simulation.

#ifndef CONFIG_H
#define CONFIG_H

namespace Config {

    // Ground-truth distance in centimeters
    constexpr double ACTUAL_DISTANCE_CM = 100.0;

    // Sensor reliability weights (dimensionless)
    constexpr double SENSOR_1_WEIGHT = 0.70;
    constexpr double SENSOR_2_WEIGHT = 0.30;

    // Standard scenario noise levels in centimeters
    constexpr double STANDARD_NOISE_1_CM = 2.0;
    constexpr double STANDARD_NOISE_2_CM = 5.0;

    // Low-noise scenario
    constexpr double LOW_NOISE_1_CM = 0.5;
    constexpr double LOW_NOISE_2_CM = 1.0;

    // High-noise scenario
    constexpr double HIGH_NOISE_1_CM = 8.0;
    constexpr double HIGH_NOISE_2_CM = 15.0;

    // Fault offset applied to Sensor 2 in centimeters
    constexpr double OUTLIER_OFFSET_CM = 40.0;

    // Fixed random seeds for reproducible simulations
    constexpr unsigned int SENSOR_1_SEED = 42;
    constexpr unsigned int SENSOR_2_SEED = 43;

    // Number of decimal places displayed
    constexpr int OUTPUT_PRECISION = 2;
}

#endif
