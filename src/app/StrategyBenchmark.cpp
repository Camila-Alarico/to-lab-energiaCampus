#include "StrategyBenchmark.h"

#include <algorithm>
#include <chrono>
#include <stdexcept>
#include <vector>

#include "AlertEngine.h"
#include "Benchmark.h"
#include "ParallelStrategy.h"
#include "SequentialStrategy.h"

namespace {

template <typename F>
double timeMs(F&& work) {
    const auto start = std::chrono::steady_clock::now();
    work();
    const auto end = std::chrono::steady_clock::now();
    return std::chrono::duration<double, std::milli>(end - start).count();
}

double medianOf(std::vector<double> values) {
    std::sort(values.begin(), values.end());
    const std::size_t mid = values.size() / 2;
    return (values.size() % 2 == 1) ? values[mid] : (values[mid - 1] + values[mid]) / 2.0;
}

}  // namespace

StrategyBenchmarkResult StrategyBenchmark::run(int buildings, int days, int iterations,
                                               int threads) {
    if (buildings <= 0 || days <= 0 || iterations <= 0) {
        throw std::invalid_argument("buildings, days e iterations deben ser mayores que cero");
    }

    const EnergyCampus campus = Benchmark::buildSyntheticCampus(buildings, days);  // no se mide
    const AlertEngine engine;
    const SequentialStrategy sequential;
    const ParallelStrategy parallel(threads);

    StrategyBenchmarkResult r;
    r.buildings = buildings;
    r.days = days;
    r.iterations = iterations;
    r.readings = campus.readingCount();
    r.threads = parallel.threadCount();

    // Calentamiento (no se mide) y comprobacion de equivalencia
    r.equivalent = (sequential.analyze(campus, engine) == parallel.analyze(campus, engine));

    // Corridas alternadas para que ninguna estrategia tenga ventaja de cache u orden
    std::vector<double> seqTimes;
    std::vector<double> parTimes;
    for (int i = 0; i < iterations; ++i) {
        seqTimes.push_back(timeMs([&] { sequential.analyze(campus, engine); }));
        parTimes.push_back(timeMs([&] { parallel.analyze(campus, engine); }));
    }

    r.sequentialMs = medianOf(seqTimes);
    r.parallelMs = medianOf(parTimes);
    r.speedup = (r.parallelMs > 0.0) ? r.sequentialMs / r.parallelMs : 0.0;
    return r;
}