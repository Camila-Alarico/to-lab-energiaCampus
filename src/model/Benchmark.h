#pragma once

#include <cstddef>

#include "EnergyCampus.h"

struct BenchmarkResult {
    int buildings = 0;
    int days = 0;
    int iterations = 0;
    std::size_t readings = 0;
    double meanMs = 0.0;
    double medianMs = 0.0;
    std::size_t bytes = 0;       // EnergyCampus::approxBytes()
    std::size_t alertCount = 0;  // evita que el compilador elimine el analisis
    double campusTotalKwh = 0.0;
};

class Benchmark {
public:
    // Campus sintetico determinista (sin alertas) para medir costo.
    static EnergyCampus buildSyntheticCampus(int buildings, int days);

    // Linea base monohilo: ranking completo + alertas, repetido 'iterations' veces.
    // Lanza std::invalid_argument si algun parametro es <= 0.
    static BenchmarkResult runAnalysisBenchmark(int buildings, int days, int iterations);
};