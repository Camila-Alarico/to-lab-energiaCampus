#pragma once

#include <vector>

#include "Alert.h"
#include "EnergyCampus.h"

class AlertEngine {
public:
    static constexpr double kCriticalFactor = 1.25;     // Critica si supera el umbral en mas de 25 %
    static constexpr double kNightPercentLimit = 20.0;  // % maximo de consumo nocturno
    static constexpr double kSpikeFactor = 2.0;         // pico: mas de 2 veces el promedio

    // Criticas primero; luego por edificio, hora y regla.
    std::vector<Alert> evaluate(const EnergyCampus& campus) const;
};