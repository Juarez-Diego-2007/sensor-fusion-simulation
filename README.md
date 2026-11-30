# Sensor-Fusion Simulation

**Course:** EECE 2140  
**Project:** Sensor-Fusion Simulation  
**Iteration:** 4 – Implementation, Testing, and Final Documentation

## Team Members

- **Diego Juarez** – Project Leader
- **Anthony Santana** – Implementation Lead

## Project Overview

The Sensor-Fusion Simulation is a C++17 console application that models two sensors measuring the same physical quantity. Each sensor generates a reading with configurable noise, and the program combines the readings using a weighted-average fusion algorithm.

The application also evaluates sensor accuracy, runs predefined testing scenarios, and stores the most recent simulation results for review.

## Features

The program includes seven main menu options:

| Option | Feature |
|---|---|
| 1 | Generate sensor readings |
| 2 | Calculate fused estimate |
| 3 | Evaluate sensor and fusion errors |
| 4 | Run low-noise scenario |
| 5 | Run medium-noise scenario |
| 6 | Run high-noise scenario |
| 7 | Display saved simulation results |
| 0 | Exit the program |

## Technologies

- C++
- C++17
- Standard C++ libraries
- Random number generation
- Console-based user interface

## How to Compile and Run

### Linux / macOS

Open a terminal in the project directory and compile using:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp src/sensor.cpp src/fusion.cpp src/tasks_sim.cpp src/evaluator.cpp src/tasks_eval.cpp -o sensor_fusion
```

Run the program:

```bash
./sensor_fusion
```

### Windows

Compile the source files using a C++17-compatible compiler. For example, with MinGW:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp src/sensor.cpp src/fusion.cpp src/tasks_sim.cpp src/evaluator.cpp src/tasks_eval.cpp -o sensor_fusion.exe
```

Run:

```bash
.\sensor_fusion.exe
```

## System Architecture

The project is organized into separate files to keep sensor generation, fusion calculations, evaluation, and menu operations modular.

| File | Responsibility |
|---|---|
| `main.cpp` | Displays the menu and handles user input |
| `sensor.h` / `sensor.cpp` | Defines the Sensor class and generates noisy readings |
| `fusion.h` / `fusion.cpp` | Implements weighted-average sensor fusion |
| `evaluator.h` / `evaluator.cpp` | Calculates absolute errors and evaluates accuracy |
| `simulation_state.h` | Stores the most recent simulation results |
| `tasks.h` | Declares simulation and evaluation task functions |
| `tasks_sim.cpp` | Implements sensor reading generation and fusion menu tasks |
| `tasks_eval.cpp` | Implements evaluation, scenarios, and saved results |

## Sensor Fusion Method

Each sensor generates a measurement based on the actual value and its configured noise level.

The fusion engine combines the two sensor readings using a weighted average:

\[
F = \frac{(R_1 \times W_1) + (R_2 \times W_2)}{W_1 + W_2}
\]

Where:

- \(F\) = fused estimate
- \(R_1\), \(R_2\) = sensor readings
- \(W_1\), \(W_2\) = sensor weights

The evaluation component calculates absolute error:

\[
E = |A - M|
\]

Where:

- \(E\) = absolute error
- \(A\) = actual value
- \(M\) = measured or fused value

The fusion engine also checks for invalid negative weights and prevents division when the total weight is not positive.

## Testing and Verification

During Iteration 4, the team reports completing testing and integration of all seven menu options.

Testing included:

- Sensor reading generation
- Weighted-average fusion calculations
- Sensor and fusion error evaluation
- Low-, medium-, and high-noise scenarios
- Saved simulation results
- Invalid menu input and edge cases
- Integration and cross-testing between team members

Screenshots and testing records were collected in the Iteration 4 Excel project plan.

## Team Contributions

### Diego Juarez – Project Leader

- Coordinated Iteration 4 project activities.
- Worked on sensor reading generation and fusion functionality.
- Updated comments and documentation in assigned source files.
- Tested sensor generation and fusion calculations.
- Cross-tested evaluation and scenario functionality.
- Assisted with integration, compilation, and final documentation.

### Anthony Santana – Implementation Lead

- Worked on evaluation and scenario functionality.
- Contributed to menu implementation and input handling.
- Updated comments and documentation in assigned source files.
- Tested evaluation, scenarios, and saved simulation results.
- Cross-tested sensor generation and fusion functionality.
- Updated project documentation and README information.

## Project Documentation

The Iteration 4 documentation is available in the `docs` directory:

- [Iteration 4 Final Report (PDF)](docs/Sensor_Fusion_Iteration4_Final_Report.pdf)
- [Iteration 4 Final Draft Project Plan (Excel)](docs/Sensor_Fusion_Iteration4_Final_Draft.xlsx)

Previous iteration documentation is also retained in the repository.

## Conclusion

Iteration 4 focused on completing the sensor-fusion simulation, integrating the program modules, testing the seven menu options, and preparing the final project documentation.

The project demonstrates how noisy sensor measurements can be combined using weighted-average fusion and evaluated using absolute error. The modular C++ design supports future improvements, including additional sensors, more advanced fusion algorithms, and expanded testing scenarios.
