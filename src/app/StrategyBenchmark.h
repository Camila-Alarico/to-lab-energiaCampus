#pragma once

#include <cstddef>

struct StrategyBenchmarkResult {
    int buildings = 0;
    int days = 0;
    int iterations = 0;
    std::size_t readings = 0;
    int threads = 0;
    double sequentialMs = 0.0;  // mediana
    double parallelMs = 0.0;    // mediana
    double speedup = 0.0;       // sequentialMs / parallelMs
    bool equivalent = false;    // ambos resultados identicos
};

class StrategyBenchmark {
public:
    // threads = 0 usa los nucleos disponibles. Lanza std::invalid_argument si
    // buildings, days o iterations son <= 0.
    static StrategyBenchmarkResult run(int buildings, int days, int iterations, int threads = 0);
};