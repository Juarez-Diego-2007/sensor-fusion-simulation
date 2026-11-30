
/*
 * File: fusion.h
 * Purpose: Declares the FusionEngine class and weighted fusion interface.
 * Owner: Diego
 */

#ifndef FUSION_H
#define FUSION_H

class FusionEngine {
public:
    // Task 2 - Owner: Diego
    // Calculates the weighted average of two sensor readings.
    static double weightedAverage(
        double reading1,
        double weight1,
        double reading2,
        double weight2
    );
};

#endif
