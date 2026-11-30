
/*
 * File: main.cpp
 * Purpose: Displays the main menu, handles user input,
 * and calls the selected task.
 * Owner: Anthony Santana
 */

#include <iostream>
#include <limits>
#include "tasks.h"

using namespace std;

// Menu (Tasks 1-7) - Anthony: Validates user input and executes selected tasks.
int main() {
    int choice;
    bool running = true;

    // Continue displaying the menu until the user exits.
    while (running) {

        cout << "\n========== SENSOR-FUSION SYSTEM ==========\n";
        cout << "1. Generate Sensor Readings\n";
        cout << "2. Calculate Fused Estimate\n";
        cout << "3. Calculate Estimation Errors\n";
        cout << "4. Run Low-Noise Scenario\n";
        cout << "5. Run High-Noise Scenario\n";
        cout << "6. Run Outlier Scenario\n";
        cout << "7. Display Simulation Results\n";
        cout << "0. Exit Program\n";
        cout << "==========================================\n";
        cout << "Enter your choice: ";

        // Validate numeric input and handle input stream errors.
        if (!(cin >> choice)) {

            // Exit the loop if the end of the input stream is reached.
            if (cin.eof()) {
                break;
            }

            // Clear the error state and discard invalid input.
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        // Execute the task corresponding to the user's menu selection.
        switch (choice) {
            case 1:
                generateSensorReadings();
                break;

            case 2:
                calculateFusedEstimate();
                break;

            case 3:
                calculateEstimationErrors();
                break;

            case 4:
                runLowNoiseScenario();
                break;

            case 5:
                runHighNoiseScenario();
                break;

            case 6:
                runOutlierScenario();
                break;

            case 7:
                displaySimulationResults();
                break;

            // Exit the program when option 0 is selected.
            case 0:
                cout << "Exiting Sensor-Fusion System.\n";
                running = false;
                break;

            // Handle unsupported numeric menu choices.
            default:
                cout << "Invalid choice. Please try again.\n";
                break;
        }
    }

    return 0;
}
