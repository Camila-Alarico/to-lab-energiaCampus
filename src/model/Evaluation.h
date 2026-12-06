#pragma once

#include <vector>

#include "Alert.h"
#include "Rule.h"

struct DetectionMetrics {
    int injected = 0;        // pares (edificio, regla) inyectados
    int detected = 0;        // inyectados que tienen alerta
    int alertPairs = 0;      // pares (edificio, regla) con alerta
    int falsePositives = 0;  // pares con alerta que no fueron inyectados
    double detectionRate = 0.0;       // % = detected / injected   (I1)
    double falsePositiveRate = 0.0;   // % = falsePositives / alertPairs   (I2)
};

class Evaluation {
public:
    static DetectionMetrics evaluateDetection(const std::vector<Alert>& alerts,
                                              const std::vector<InjectedAnomaly>& injected);
};