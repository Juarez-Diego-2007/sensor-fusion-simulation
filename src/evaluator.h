/*
 * File: evaluator.h
 * Purpose: Declares the Evaluation class and error calculation interface.
 * Owner: Anthony Santana
 */

#ifndef EVALUATOR_H
#define EVALUATOR_H

class Evaluation {
private:
    double sensor1Error;
    double sensor2Error;
    double fusedError;

public:
    // Task 3 - Anthony: Initializes the absolute errors for both sensors and fusion.
    Evaluation(double actualDistance,
               double sensor1Reading,
               double sensor2Reading,
               double fusedEstimate);

    // Task 3 - Anthony: Calculates the absolute error between actual and measured values.
    static double absoluteError(double actual,
                                double measured);

    // Task 3 - Anthony: Displays estimation errors and compares sensor accuracy.
    void printReport() const;
};

#endif