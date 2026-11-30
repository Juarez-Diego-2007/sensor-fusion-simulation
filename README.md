# Sensor-Fusion Simulation

**EECE 2140 — Iteration 4: Implementation, Testing, and Final Documentation**

**Project Team:** Diego Juarez (Project Leader) and Anthony Santana  
**Repository:** https://github.com/Juarez-Diego-2007/sensor-fusion-simulation

---

## Project Overview

This project is a C++17 text-based sensor-fusion simulation that models two sensors measuring the distance to an obstacle.

Each sensor generates a reading containing normally distributed random noise. A weighted-average algorithm combines the two readings into a fused estimate. The program then calculates and compares the absolute errors of the individual sensors and the fused estimate against the known actual distance.

The simulation demonstrates how sensor noise, reliability weights, and faulty sensor readings can affect estimation accuracy.

The program uses software-generated data and does not require physical sensors, external libraries, or graphics.

## Iteration 4 Project Status

Iteration 4 focused on completing implementation, testing all seven menu options, cross-testing between team members, improving code documentation, and preparing the final project deliverables.

The team reports that:

- All seven menu options were implemented and tested.
- Normal and invalid-input/edge-case tests were completed.
- Both team members cross-tested code written by the other member.
- Integration workflows were tested successfully.
- The project compiled successfully using C++17 and warning flags.
- Source-code comments and ownership documentation were updated.
- The README, Excel project plan, and final PDF report were prepared.

Testing screenshots and recorded results are maintained in the Iteration 4 Excel project plan.

## Requirements

- C++17-compatible compiler (`g++` recommended)
- Linux, macOS, or Windows with WSL
- Terminal
- VS Code or another text editor (optional)

No external libraries are required.

## Build and Run

Open a terminal in the root directory of the repository (the folder containing `src/`).

### Compile

```bash
g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp src/sensor.cpp src/fusion.cpp src/tasks_sim.cpp src/evaluator.cpp src/tasks_eval.cpp -o sensor_fusion
```

### Run

On Linux or macOS:

```bash
./sensor_fusion
```

On Windows PowerShell:

```powershell
.\sensor_fusion.exe
```

Recompile after modifying any C++ source files.

## Main Menu

The program provides seven simulation tasks and an exit option.

| Option | Task | Description |
|---|---|---|
| 1 | Generate Sensor Readings | Generates two noisy sensor readings using the actual distance of 100 cm and saves the readings. |
| 2 | Calculate Fused Estimate | Calculates the weighted average using the saved sensor readings. |
| 3 | Calculate Estimation Errors | Calculates and compares the absolute errors of both sensors and the fused estimate. |
| 4 | Run Low-Noise Scenario | Simulates sensors operating with lower noise levels. |
| 5 | Run High-Noise Scenario | Simulates sensors operating with higher noise levels. |
| 6 | Run Outlier Scenario | Introduces an artificial 40 cm error to Sensor 2 and evaluates its effect on fusion. |
| 7 | Display Simulation Results | Displays the most recently saved simulation results. |
| 0 | Exit Program | Exits the application. |

### Recommended Workflow

For a standard simulation:

1. Select Option 1 to generate sensor readings.
2. Select Option 2 to calculate the fused estimate.
3. Select Option 3 to calculate estimation errors.
4. Select Option 7 to display the saved results.
5. Select Option 0 to exit.

Options 4, 5, and 6 can be run independently. Option 7 can then be used to display the saved scenario.

Simulation results are stored in memory and reset when the program closes.

## Sensor Model and Calculations

The standard simulation uses:

| Parameter | Value |
|---|---:|
| Actual distance | 100.0 cm |
| Sensor 1 weight | 0.7 |
| Sensor 2 weight | 0.3 |
| Sensor 1 standard noise level | 2.0 |
| Sensor 2 standard noise level | 5.0 |

### Weighted Average Fusion

The FusionEngine calculates the weighted estimate using:

```text
fused = (weight1 * reading1 + weight2 * reading2)
        / (weight1 + weight2)
```

The implementation validates the sensor weights and rejects negative weights or a nonpositive total weight.

### Absolute Error

The Evaluation class calculates the absolute error:

```text
absolute_error = abs(actual_distance - estimate)
```

A smaller absolute error indicates a more accurate estimate for that particular simulation.

Fusion is not guaranteed to outperform both individual sensors on every random run.

### Simulation Scenarios

| Scenario
