#include "Benchmark.h"

#include <algorithm>
#include <chrono>
#include <stdexcept>
#include <string>
#include <vector>

#include "AlertEngine.h"
#include "ConsumptionAnalyzer.h"

EnergyCampus Benchmark::buildSyntheticCampus(int buildings, int days) {
    EnergyCampus campus;
    for (int b = 0; b < buildings; ++b) {
        const double base = 10.0 + (b % 5) * 5.0;
        const int id = campus.addBuilding("Edificio " + std::to_string(b + 1), base * 2.0);
        for (int h = 0; h < days * 24; ++h) {
            const int hourOfDay = h % 24;
            const double level = (hourOfDay >= 7 && hourOfDay <= 20) ? 1.0 : 0.3;
            const double noise = ((b * 31 + h * 17) % 7) * 0.02;
            campus.addReading(id, h, base * (level + noise));
        }
    }
    return campus;
}

BenchmarkResult Benchmark::runAnalysisBenchmark(int buildings, int days, int iterations) {
    if (buildings <= 0 || days <= 0 || iterations <= 0) {
        throw std::invalid_argument("buildings, days e iterations deben ser mayores que cero");
    }

    const EnergyCampus campus = buildSyntheticCampus(buildings, days);
    const AlertEngine engine;

    BenchmarkResult result;
    result.buildings = buildings;
    result.days = days;
    result.iterations = iterations;
    result.readings = campus.readingCount();
    result.bytes = campus.approxBytes();

    std::vector<double> times;
    times.reserve(static_cast<std::size_t>(iterations));

    for (int i = 0; i < iterations; ++i) {
        const auto start = std::chrono::steady_clock::now();

        const auto ranking = ConsumptionAnalyzer::ranking(campus, campus.buildingCount());
        const double total = ConsumptionAnalyzer::campusTotal(campus);
        const auto alerts = engine.evaluate(campus);

        const auto end = std::chrono::steady_clock::now();
        times.push_back(std::chrono::duration<double, std::milli>(end - start).count());

        result.alertCount = alerts.size() + ranking.size() * 0;
        result.campusTotalKwh = total;
    }

    double sum = 0.0;
    for (double t : times) {
        sum += t;
    }
    result.meanMs = sum / static_cast<double>(times.size());

    std::sort(times.begin(), times.end());
    const std::size_t mid = times.size() / 2;
    result.medianMs = (times.size() % 2 == 1) ? times[mid] : (times[mid - 1] + times[mid]) / 2.0;
    return result;
}