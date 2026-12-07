#pragma once

#include <vector>

#include "Alert.h"
#include "ConsumptionAnalyzer.h"

struct AnalysisResult {
    std::vector<BuildingSummary> summaries;  // de mayor a menor consumo
    double campusTotalKwh = 0.0;             // suma de los totales por edificio, en orden de id
    std::vector<Alert> alerts;               // orden canonico (AlertEngine::sortAlerts)

    bool operator==(const AnalysisResult&) const = default;
};