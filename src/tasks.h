
/*
 * File: tasks.h
 * Purpose: Declares the task functions used by the main menu.
 * Owner: Anthony Santana
 */

#ifndef TASKS_H
#define TASKS_H

// Diego's simulation functions

// Task 1 - Diego: Generates and saves sensor readings.
void generateSensorReadings();

// Task 2 - Diego: Calculates the weighted fused estimate.
void calculateFusedEstimate();


// Anthony's evaluation and scenario functions

// Task 3 - Anthony: Calculates and compares estimation errors.
void calculateEstimationErrors();

// Task 4 - Anthony: Runs and evaluates the low-noise scenario.
void runLowNoiseScenario();

// Task 5 - Anthony: Runs and evaluates the high-noise scenario.
void runHighNoiseScenario();

// Task 6 - Anthony: Simulates and evaluates a faulty sensor.
void runOutlierScenario();

// Task 7 - Anthony: Displays the latest saved simulation results.
void displaySimulationResults();

#endif
