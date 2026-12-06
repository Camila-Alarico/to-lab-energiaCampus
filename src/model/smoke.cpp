#include <iomanip>
#include <iostream>

#include "AlertEngine.h"
#include "Benchmark.h"
#include "ConsumptionAnalyzer.h"
#include "Evaluation.h"
#include "HourUtils.h"
#include "SampleData.h"

int main() {
    std::cout << std::fixed << std::setprecision(2);
    const EnergyCampus campus = buildSampleCampus();

    std::cout << "--- Resumen ---\n";
    std::cout << "Total campus: " << ConsumptionAnalyzer::campusTotal(campus) << " kWh\n";
    for (const BuildingSummary& s : ConsumptionAnalyzer::ranking(campus, 3)) {
        std::cout << "  " << s.name << ": " << s.totalKwh << " kWh, pico " << s.peakKwh
                  << " a las " << hourOfDay(s.peakHour) << ":00, nocturno " << s.nightPercent
                  << " %\n";
    }

    std::cout << "--- Alertas ---\n";
    const AlertEngine engine;
    const auto alerts = engine.evaluate(campus);
    for (const Alert& a : alerts) {
        const std::string& name = campus.findBuilding(a.building)->name();
        std::cout << "  [" << (a.severity == Severity::Critical ? "Critica" : "Advertencia")
                  << "] " << name << " - ";
        if (a.rule == Rule::Night) {
            std::cout << "Nocturno: " << a.value << " % del consumo (limite " << a.reference
                      << " %)\n";
        } else {
            std::cout << (a.rule == Rule::Limit ? "Limite" : "Pico") << " a las "
                      << hourOfDay(a.hour) << ":00 (dia " << dayOf(a.hour) << "): " << a.value
                      << " kWh (referencia " << a.reference << ")\n";
        }
    }

    std::cout << "--- Evaluacion ---\n";
    const DetectionMetrics m = Evaluation::evaluateDetection(alerts, sampleInjectedAnomalies());
    std::cout << "  Inyectadas " << m.injected << ", detectadas " << m.detected << ", tasa "
              << m.detectionRate << " %\n";
    std::cout << "  Pares con alerta " << m.alertPairs << ", falsos positivos "
              << m.falsePositives << " (" << m.falsePositiveRate << " %)\n";

    std::cout << "--- Benchmark 50 x 30 (5 corridas) ---\n";
    const BenchmarkResult r = Benchmark::runAnalysisBenchmark(50, 30, 5);
    std::cout << "  Lecturas " << r.readings << ", media " << r.meanMs << " ms, mediana "
              << r.medianMs << " ms, memoria " << r.bytes << " bytes\n";
    return 0;
}