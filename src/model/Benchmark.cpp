#include "Benchmark.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <numeric>
#include <stdexcept>
#include <string>
#include <vector>

#include "AlertEngine.h"
#include "ConsumptionAnalyzer.h"

namespace {

template <typename F>
double elapsedMs(F&& work) {
    const auto start = std::chrono::steady_clock::now();
    work();
    const auto end = std::chrono::steady_clock::now();
    return std::chrono::duration<double, std::milli>(end - start).count();
}

}  // namespace

EnergyCampus Benchmark::buildSyntheticCampus(int buildings, int days) {
    if (buildings <= 0 || days <= 0) {
        throw std::invalid_argument("El numero de edificios y dias debe ser mayor que cero");
    }

    EnergyCampus campus;
    const int totalHours = days * 24;
    for (int b = 0; b < buildings; ++b) {
        const double limit = 40.0 + (b % 5) * 10.0;
        const int id = campus.addBuilding("Edificio " + std::to_string(b + 1), limit);
        campus.reserveReadings(id, static_cast<std::size_t>(days) * 24);
        for (int h = 0; h < totalHours; ++h) {
            const int hod = h % 24;
            const double base = (hod >= 8 && hod <= 20) ? 25.0 : 4.0;
            const double wave = 5.0 * std::sin(static_cast<double>(h + b) * 0.25);
            const double spike = (b % 7 == 0 && h % 97 == 15) ? limit * 1.35 : 0.0;
            campus.addReading(id, h, std::max(0.5, base + wave + spike));
        }
    }
    return campus;
}

BenchmarkResult Benchmark::runAnalysisBenchmark(int buildings, int days, int iterations) {
    if (iterations <= 0) {
        throw std::invalid_argument("El numero de iteraciones debe ser mayor que cero");
    }

    const EnergyCampus campus = buildSyntheticCampus(buildings, days);  // no se mide
    const AlertEngine engine;

    std::vector<double> times;
    times.reserve(static_cast<std::size_t>(iterations));
    for (int i = 0; i < iterations; ++i) {
        times.push_back(elapsedMs([&] {
            const auto top = ConsumptionAnalyzer::ranking(campus, 3);
            const double total = ConsumptionAnalyzer::campusTotal(campus);
            const auto alerts = engine.evaluate(campus);
            (void)top;
            (void)total;
            (void)alerts;
        }));
    }

    std::sort(times.begin(), times.end());
    const std::size_t mid = times.size() / 2;
    const double median = (times.size() % 2 == 1)
                              ? times[mid]
                              : (times[mid - 1] + times[mid]) / 2.0;
    const double mean = std::accumulate(times.begin(), times.end(), 0.0) /
                        static_cast<double>(times.size());

    BenchmarkResult result;
    result.buildings = buildings;
    result.days = days;
    result.iterations = iterations;
    result.readings = campus.readingCount();
    result.meanMs = mean;
    result.medianMs = median;
    result.bytes = campus.approxBytes();
    return result;
}