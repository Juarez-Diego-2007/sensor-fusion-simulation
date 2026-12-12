# Sensor-Fusion Simulation

**Course:** EECE 2140 – Computing Fundamentals for Engineers  
**University:** Northeastern University  
**Project:** Sensor-Fusion Simulation  
**Semester:** Fall 2026  

## Team Members

- **Diego Juarez**
- **Anthony Santana Ortega** 

## Project Overview

The Sensor-Fusion Simulation is a C++17 console application that models two sensors measuring the distance to an obstacle. Each sensor generates a measurement with configurable random noise, and the program combines the readings using a weighted-average sensor fusion algorithm.

The purpose of this project is to demonstrate how combining multiple sensor readings can improve measurement accuracy and how excessive noise or sensor faults can affect the reliability of a fused estimate.

The application evaluates individual sensor accuracy, calculates fused estimates, runs predefined testing scenarios, and stores the most recent simulation results for review.

This project is entirely software-based and does not require physical sensors or external hardware.

## Project Objectives

- Simulate two sensors measuring a known distance.
- Generate sensor readings using normally distributed random noise.
- Implement a weighted-average sensor fusion algorithm.
- Calculate and compare individual sensor and fused estimation errors.
- Evaluate normal, low-noise, high-noise, and fault scenarios.
- Store and display the most recent simulation results.
- Handle invalid user input and missing simulation data.
- Demonstrate object-oriented programming and modular software design.

## Features

The program includes seven main menu options and an exit option:

| Option | Feature |
|---|---|
| 1 | Generate sensor readings |
| 2 | Calculate fused estimate |
| 3 | Evaluate sensor and fusion errors |
| 4 | Run low-noise scenario |
| 5 | Run high-noise scenario |
| 6 | Run outlier / sensor fault scenario |
| 7 | Display saved simulation results |
| 0 | Exit the program |

Options 1, 2, and 3 operate on the same saved sensor readings. Options 4, 5, and 6 independently generate sensor readings, calculate a fused estimate, evaluate errors, and save their results.

Option 7 displays the latest simulation results without generating new measurements.

## Technologies and Requirements

- C++17
- Standard C++ libraries
- Object-oriented programming
- Random number generation
- Console-based user interface
- Git and GitHub
- Visual Studio Code
- C++17-compatible compiler, such as g++

No external C++ libraries or physical hardware are required.

## How to Compile and Run

### Linux / macOS / Windows WSL

Open a terminal in the root project directory containing the `src` folder.

Compile the program using:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp src/sensor.cpp src/fusion.cpp src/tasks_sim.cpp src/evaluator.cpp src/tasks_eval.cpp -o sensor_fusion
```

Run the program:

```bash
./sensor_fusion
```

The compilation flags enable additional compiler warnings to help identify potential programming errors.

### Windows

Using a C++17-compatible compiler such as MinGW, compile the program using:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp src/sensor.cpp src/fusion.cpp src/tasks_sim.cpp src/evaluator.cpp src/tasks_eval.cpp -o sensor_fusion.exe
```

Run the program:

```powershell
.\sensor_fusion.exe
```

Recompile the program after making changes to any source files.

## How to Use the Program

For a standard simulation, enter the following menu options in order:

```text
1
2
3
7
0
```

This sequence performs the following operations:

1. Generates two sensor readings.
2. Calculates the weighted-average fused estimate.
3. Evaluates individual sensor and fused estimation errors.
4. Displays the saved simulation results.
5. Exits the program.

Options 4, 5, and 6 can be selected independently to evaluate different noise conditions and sensor faults.

## System Architecture

The project is organized into separate source and header files to maintain modularity and separate the responsibilities of each component.

| File | Responsibility |
|---|---|
| `main.cpp` | Displays the main menu, validates input, and dispatches tasks |
| `sensor.h` | Declares the Sensor class |
| `sensor.cpp` | Implements sensor behavior and noisy measurement generation |
| `fusion.h` | Declares the FusionEngine class |
| `fusion.cpp` | Implements weighted-average sensor fusion |
| `evaluator.h` | Declares the Evaluation class |
| `evaluator.cpp` | Calculates absolute errors and evaluates accuracy |
| `simulation_state.h` | Defines shared simulation state and saved results |
| `tasks.h` | Declares simulation and evaluation task functions |
| `tasks_sim.cpp` | Implements sensor generation and fusion tasks |
| `tasks_eval.cpp` | Implements evaluation, testing scenarios, and saved results |

## Class Design

### Sensor

The Sensor class represents an individual simulated distance sensor.

Its responsibilities include:

- Storing the sensor name.
- Storing the configured noise level.
- Storing the sensor reliability weight.
- Generating a noisy measurement.
- Providing access to sensor information.

### FusionEngine

The FusionEngine class combines sensor measurements using a weighted-average algorithm.

Its responsibilities include:

- Receiving sensor readings and weights.
- Validating sensor weights.
- Calculating the fused estimate.
- Preventing division by an invalid total weight.

### Evaluation

The Evaluation class evaluates the accuracy of individual sensor measurements and fused estimates.

Its responsibilities include:

- Calculating absolute estimation errors.
- Comparing individual sensor errors.
- Comparing fused estimation errors.
- Displaying accuracy evaluation results.

### LastSimulation

The LastSimulation structure stores the most recent simulation data, including:

- Ground-truth distance.
- Individual sensor readings.
- Sensor weights.
- Fused estimate.
- Scenario information.
- Simulation availability and fusion status.

Shared simulation state allows multiple menu operations to use the same sensor measurements.

## System Data Flow

```text
User Menu Selection
        |
        v
Configure Simulation Parameters
        |
        v
Generate Sensor 1 and Sensor 2 Readings
        |
        v
Calculate Weighted-Average Fusion
        |
        v
Evaluate Absolute Estimation Errors
        |
        v
Save Simulation Results
        |
        v
Display Results
```

## Sensor Model

Each sensor generates a measurement based on the known ground-truth distance and its configured random noise level.

The sensor measurement model is:

```math
R_i = D + \epsilon_i
```

Where:

- `R_i` = simulated sensor reading in centimeters.
- `D` = actual ground-truth distance in centimeters.
- `epsilon_i` = normally distributed random measurement noise.

The measurement noise follows a normal distribution with a mean of zero and a configurable standard deviation:

```math
\epsilon_i \sim N(0,\sigma_i^2)
```

A larger standard deviation produces greater measurement variability.

## Simulation Parameters

| Parameter | Value | Unit |
|---|---:|---|
| Ground-truth distance | 100.0 | cm |
| Sensor 1 weight | 0.70 | Dimensionless |
| Sensor 2 weight | 0.30 | Dimensionless |
| Standard Sensor 1 noise | 2.0 | cm |
| Standard Sensor 2 noise | 5.0 | cm |
| Low-noise Sensor 1 | 0.5 | cm |
| Low-noise Sensor 2 | 1.0 | cm |
| High-noise Sensor 1 | 8.0 | cm |
| High-noise Sensor 2 | 15.0 | cm |
| Sensor 2 fault offset | 40.0 | cm |

Noise values represent the standard deviation of the normal distribution rather than a maximum possible error.

Sensor 1 is assigned a greater weight to represent a sensor that is expected to be more reliable.

## Sensor Fusion Method

The fusion engine combines two sensor readings using a weighted average:

```math
F = \frac{R_1W_1+R_2W_2}{W_1+W_2}
```

Where:

- `F` = fused estimate.
- `R1` = Sensor 1 reading.
- `R2` = Sensor 2 reading.
- `W1` = Sensor 1 weight.
- `W2` = Sensor 2 weight.

Since the configured sensor weights are 0.70 and 0.30, the equation simplifies to:

```math
F = 0.70R_1+0.30R_2
```

The fusion engine checks for invalid negative weights and prevents division when the total weight is not positive.

## Error Evaluation

The evaluation component calculates absolute estimation error using:

```math
E = |A-M|
```

Where:

- `E` = absolute estimation error in centimeters.
- `A` = actual ground-truth distance in centimeters.
- `M` = measured or fused distance in centimeters.

The program calculates the absolute error of Sensor 1, Sensor 2, and the fused estimate.

A smaller absolute error indicates a more accurate estimate for that particular simulation.

Sensor fusion is not guaranteed to outperform both individual sensors in every simulation.

## Simulation Scenarios

| Scenario | Sensor 1 Noise (cm) | Sensor 2 Noise (cm) | Description |
|---|---:|---:|---|
| Standard | 2.0 | 5.0 | Normal sensor operation |
| Low noise | 0.5 | 1.0 | Reduced measurement variability |
| High noise | 8.0 | 15.0 | Increased measurement variability |
| Outlier | 2.0 | 5.0 | Adds a 40 cm fault offset to Sensor 2 |

### Standard Scenario

Simulates normal sensor operation using two sensors with different noise levels and reliability weights.

### Low-Noise Scenario

Reduces the noise levels of both sensors to demonstrate performance under favorable measurement conditions.

### High-Noise Scenario

Increases the noise levels of both sensors to evaluate the effectiveness of sensor fusion under greater measurement uncertainty.

### Outlier Scenario

Adds a positive 40 cm offset to Sensor 2 to simulate an inaccurate or faulty sensor.

This scenario demonstrates that a faulty measurement can negatively affect the fused estimate when fixed sensor weights are used.

## Example Input and Output

For a standard simulation, the user can select options 1, 2, and 3.

Example recorded measurements:

```text
Actual distance: 100.00 cm

Sensor 1 reading: 96.88 cm
Sensor 2 reading: 100.07 cm

Sensor 1 weight: 0.70
Sensor 2 weight: 0.30

Fused estimate: 97.84 cm

Sensor 1 absolute error: 3.12 cm
Sensor 2 absolute error: 0.07 cm
Fused absolute error: 2.16 cm
```

The weighted-average calculation can be verified manually:

```text
Fused estimate = (96.88 × 0.70) + (100.07 × 0.30)
Fused estimate = 97.837 cm
Fused estimate ≈ 97.84 cm

Absolute error = |100.00 - 97.84|
Absolute error = 2.16 cm
```

This example demonstrates that the fused estimate can improve upon one sensor without necessarily outperforming the most accurate individual sensor.

The output above represents previously recorded measurements and is not guaranteed to match every simulation run.

## Testing and Verification

During Iteration 4, the team performed manual testing, integration testing, and cross-testing of the seven main menu options.

Testing focused on:

- Sensor reading generation.
- Weighted-average fusion calculations.
- Absolute error calculations.
- Normal operating conditions.
- Low-noise conditions.
- High-noise conditions.
- Sensor fault conditions.
- Saved simulation results.
- Invalid menu input.
- Missing simulation data.
- Integration between software components.

### Manual Test Cases

The following tests can be reproduced using the main menu:

| Test ID | Test Case | Input | Expected Result |
|---|---|---|---|
| T01 | Sensor generation | 1 | Generate and save two sensor readings |
| T02 | Weighted fusion | 1, 2 | Calculate fusion using saved readings |
| T03 | Error evaluation | 1, 2, 3 | Display individual and fused errors |
| T04 | Low-noise scenario | 4 | Generate and evaluate low-noise readings |
| T05 | High-noise scenario | 5 | Generate and evaluate high-noise readings |
| T06 | Sensor fault scenario | 6 | Apply a 40 cm fault to Sensor 2 |
| T07 | Saved results | 4, 7 | Display the same saved simulation results |
| T08 | Missing sensor readings | 2 before 1 | Display a prerequisite warning |
| T09 | Missing fused estimate | 1, 3 | Display a prerequisite warning |
| T10 | Missing saved results | 7 at startup | Display a missing-results message |
| T11 | Invalid numeric input | 99 | Reject the invalid menu selection |
| T12 | Invalid text input | hello | Handle invalid input and return to the menu |
| T13 | Program termination | 0 | Exit the program normally |

### Recorded Simulation Results

The following table contains previously recorded manual simulation examples.

All measurements and errors are expressed in centimeters.

| Scenario | Actual | Sensor 1 | Sensor 2 | Fused | Sensor 1 Error | Sensor 2 Error | Fused Error |
|---|---:|---:|---:|---:|---:|---:|---:|
| Standard | 100.00 | 96.88 | 100.07 | 97.84 | 3.12 | 0.07 | 2.16 |
| Low noise | 100.00 | 100.07 | 99.79 | 99.99 | 0.07 | 0.21 | 0.01 |
| High noise | 100.00 | 91.69 | 122.86 | 101.04 | 8.31 | 22.86 | 1.04 |
| Outlier | 100.00 | 99.77 | 142.64 | 112.63 | 0.23 | 42.64 | 12.63 |

### Results Analysis

The recorded low-noise scenario produced a fused error of 0.01 cm.

In the high-noise scenario, sensor fusion reduced the estimation error to 1.04 cm compared with individual sensor errors of 8.31 cm and 22.86 cm.

In the outlier scenario, the faulty Sensor 2 measurement increased the fused estimation error to 12.63 cm.

These results demonstrate that weighted-average sensor fusion can improve estimation accuracy under certain conditions but remains sensitive to inaccurate sensor measurements.

The recorded examples represent individual trials rather than statistical results from repeated simulations.

### Automated Testing

The project includes an automated testing program written in C++17.

The testing program verifies the functionality and mathematical
accuracy of the sensor-fusion simulation.

#### Requirements

- C++17-compatible compiler (g++)
- Bash terminal

No external testing libraries or Python dependencies are required.

#### Running the Tests

From the root project directory, execute:

```bash
bash tests/run_tests.sh
```

The script compiles the simulation and automated testing program
before executing the test cases.

#### Automated Test Coverage

- Standard simulation workflow
- Low-noise scenario
- High-noise scenario
- Outlier and sensor fault scenario
- Weighted-average fusion calculations
- Absolute estimation error calculations
- Missing sensor readings
- Missing fused estimates
- Missing saved simulation results
- Invalid numerical input
- Invalid text input
- Simulation reproducibility
- Normal program termination

The testing program displays individual PASS or FAIL results
and provides a summary of the completed tests.

## Reproducibility

The simulation uses normally distributed random noise
with fixed random seeds to ensure reproducibility.

- Sensor 1 random seed: 42
- Sensor 2 random seed: 43

All simulation parameters and random seeds are stored
in `src/config.h`.

The program uses the C++ mt19937 random-number generator.

Repeated program executions using the same menu inputs
and compiler environment produce identical simulation
results.

Consecutive measurements within the same execution can
still produce different readings because the random-number
generators maintain their internal state.

Reproducibility is verified through the automated C++ tests.

Run the tests using:

    bash tests/run_tests.sh

## Comparison with Real Sensors

The simulation represents a simplified version of a real-world distance-sensing system.

Real distance sensors, such as ultrasonic sensors and time-of-flight sensors, can experience measurement errors caused by environmental conditions, calibration issues, interference, and hardware limitations.

| Simulation | Real-World Device |
|---|---|
| Software-generated measurements | Physical sensor measurements |
| Normally distributed noise | Noise affected by environmental and hardware conditions |
| Fixed sensor reliability weights | Reliability may change during operation |
| Artificial 40 cm fault | Physical faults, interference, or communication errors |
| Fixed ground-truth distance | Changing target distances |
| Immediate measurements | Sampling delays and synchronization requirements |

Although this simulation demonstrates the fundamental mathematics of sensor fusion, physical hardware testing would be required to validate real-world performance.

## Project Limitations

- The simulation uses only two sensors.
- The actual distance is fixed at 100 cm.
- Sensor reliability weights are constant.
- Random noise is represented using a simplified normal distribution.
- The fusion algorithm does not automatically detect or reject faulty readings.
- Simulation results are stored in memory and are lost when the program exits.
- Physical hardware and environmental conditions are not modeled.
- Numerical results may vary between program executions.
- Individual test examples do not establish long-term statistical performance.

## Future Improvements

Potential future improvements include:

- Adding additional simulated sensors.
- Implementing adaptive sensor reliability weights.
- Adding automatic outlier detection.
- Supporting fixed or configurable random seeds.
- Adding automated unit tests and scripted scenario tests.
- Performing repeated simulations and statistical analysis.
- Allowing the user to configure the ground-truth distance.
- Exporting simulation results to CSV files.
- Implementing more advanced sensor fusion algorithms.
- Testing the algorithm using physical distance sensors.

## Repository Structure

```text
sensor-fusion-simulation/
|
|-- src/
|   |-- main.cpp
|   |-- sensor.h
|   |-- sensor.cpp
|   |-- fusion.h
|   |-- fusion.cpp
|   |-- evaluator.h
|   |-- evaluator.cpp
|   |-- simulation_state.h
|   |-- tasks.h
|   |-- tasks_sim.cpp
|   |-- tasks_eval.cpp
|
|-- docs/
|   |-- Sensor_Fusion_Iteration4_Final_Report.pdf
|   |-- Sensor_Fusion_Iteration4_Final_Draft.xlsx
|   |-- Previous iteration documentation
|
|-- README.md
|-- .gitignore
```

## Team Contributions

### Diego Juarez

- Coordinated Iteration 4 project activities.
- Developed and maintained sensor generation functionality.
- Developed weighted-average sensor fusion functionality.
- Implemented and documented the Sensor and FusionEngine components.
- Updated comments in assigned source files.
- Tested sensor generation and fusion calculations.
- Cross-tested evaluation and scenario functionality.
- Assisted with integration, compilation, and final documentation.

### Anthony Santana Ortega 

- Developed and maintained evaluation functionality.
- Implemented absolute estimation error calculations.
- Implemented low-noise, high-noise, and outlier scenarios.
- Contributed to menu implementation and input handling.
- Implemented saved simulation results functionality.
- Updated comments in assigned source files.
- Tested evaluation, scenarios, and saved simulation results.
- Cross-tested sensor generation and fusion functionality.
- Updated the README and project documentation.
- Assisted with integration and final project preparation.

### Shared Responsibilities

Both team members contributed to:

- System planning and design.
- Interface coordination.
- Code review.
- Integration testing.
- Debugging.
- GitHub collaboration.
- Final documentation.
- Project presentation and preparation.

## GitHub Collaboration

Git and GitHub were used for source control and team collaboration throughout the project.

The team divided implementation responsibilities between sensor generation and fusion functionality, and evaluation and scenario functionality.

Both members contributed to implementation, testing, integration, documentation, and review of the final software.

GitHub commit history and pull requests provide additional records of individual contributions and project development.

## Project Documentation

The Iteration 4 documentation is available in the `docs` directory:

- [Iteration 4 Final Report (PDF)](docs/Sensor_Fusion_Iteration4_Final_Report.pdf)
- [Iteration 4 Final Draft Project Plan (Excel)](docs/Sensor_Fusion_Iteration4_Final_Draft.xlsx)

Previous iteration documentation is also retained in the repository.

## Conclusion

The Sensor-Fusion Simulation demonstrates how multiple noisy sensor measurements can be combined using weighted-average fusion and evaluated using absolute estimation error.

The simulation successfully demonstrates normal sensor operation, varying noise conditions, sensor faults, and saved simulation results through a modular C++17 console application.

The recorded results demonstrate that sensor fusion can improve measurement accuracy under certain conditions. However, fixed-weight fusion remains sensitive to faulty measurements and does not always outperform the most accurate individual sensor.

Through this project, the team applied object-oriented programming, mathematical modeling, random number generation, software testing, modular system design, and GitHub collaboration.

The completed simulation provides a foundation for future improvements involving adaptive fusion algorithms, automated testing, fault detection, reproducible simulations, and physical sensor integration.
