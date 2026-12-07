#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "Building.h"
#include "EnergyCampus.h"

struct BuildingSummary {
    int buildingId = 0;
    std::string name;
    double totalKwh = 0.0;
    double averageKwh = 0.0;
    double peakKwh = 0.0;
    int peakHour = -1;          // -1 si el edificio no tiene lecturas
    double nightPercent = 0.0;  // % del consumo entre 00:00 y 05:59
    bool operator==(const BuildingSummary&) const = default;
};

class ConsumptionAnalyzer {
public:
    static BuildingSummary summarize(const Building& building);
    static double campusTotal(const EnergyCampus& campus);
    // Los n edificios de mayor consumo, en orden descendente.
    static std::vector<BuildingSummary> ranking(const EnergyCampus& campus, std::size_t n);
    // Orden descendente por consumo total (desempata por id).
    static void sortByTotal(std::vector<BuildingSummary>& list);
};