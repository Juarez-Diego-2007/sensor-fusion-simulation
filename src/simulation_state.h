
/*
 * File: simulation_state.h
 * Purpose: Defines the shared state used to store the latest simulation results.
 * Owner: Anthony Santana
 */

#ifndef SIMULATION_STATE_H
#define SIMULATION_STATE_H

#include <string>
using namespace std;

// Shared State (Tasks 1-7) - Anthony: Stores the latest simulation results.
struct LastSimulation {

    // Indicates whether sensor readings or simulation results are available.
    bool available = false;

    // Stores the name of the most recent simulation scenario.
    string scenario;

    // Stores the actual distance, sensor readings and fused estimate.
    double actualDistance = 0.0;
    double reading1 = 0.0;
    double reading2 = 0.0;
    double fusedEstimate = 0.0;

    // Stores the reliability weights of both sensors.
    double weight1 = 0.0;
    double weight2 = 0.0;

    // Complete scenarios already have a fused estimate.
    // Option 1 sets this to false until option 2 runs.
    bool fusedAvailable = true;
};

// Shared State - Anthony: Declares the shared variable used by both task files.
extern LastSimulation lastSimulation;

#endif
