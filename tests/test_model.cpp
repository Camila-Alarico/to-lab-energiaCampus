#include <QtTest>

#include <cstddef>
#include <stdexcept>

#include "AlertEngine.h"
#include "Benchmark.h"
#include "ConsumptionAnalyzer.h"
#include "EnergyCampus.h"
#include "Evaluation.h"
#include "SampleData.h"

class TestModel : public QObject {
    Q_OBJECT

private:
    AlertEngine engine_;

private slots:
    // CP-01: lecturas en horas 3, 1 y 3 -> 2 lecturas ordenadas; la hora 3 conserva el ultimo valor
    void cp01_lecturasOrdenadasYReemplazo() {
        EnergyCampus campus;
        const int id = campus.addBuilding("A", 10.0);
        QVERIFY(campus.addReading(id, 3, 5.0));
        QVERIFY(campus.addReading(id, 1, 2.0));
        QVERIFY(campus.addReading(id, 3, 7.0));

        const auto& readings = campus.findBuilding(id)->readings();
        QCOMPARE(readings.size(), std::size_t{2});
        QCOMPARE(readings[0].hour, 1);
        QCOMPARE(readings[1].hour, 3);
        QCOMPARE(readings[1].kwh, 7.0);
    }

    // CP-02: datos invalidos
    void cp02_validaciones() {
        EnergyCampus campus;
        QVERIFY_EXCEPTION_THROWN(campus.addBuilding("", 10.0), std::invalid_argument);
        QVERIFY_EXCEPTION_THROWN(campus.addBuilding("   ", 10.0), std::invalid_argument);
        QVERIFY_EXCEPTION_THROWN(campus.addBuilding("X", 0.0), std::invalid_argument);
        QCOMPARE(campus.buildingCount(), std::size_t{0});

        const int id = campus.addBuilding("A", 10.0);
        QVERIFY(!campus.addReading(id, -1, 5.0));
        QVERIFY(!campus.addReading(id, 3, -2.0));
        QVERIFY(!campus.addReading(99, 3, 5.0));
        QCOMPARE(campus.readingCount(), std::size_t{0});
    }

    // CP-03: resumen de un edificio
    void cp03_resumenEdificio() {
        EnergyCampus campus;
        const int id = campus.addBuilding("A", 100.0);
        campus.addReading(id, 0, 10.0);
        campus.addReading(id, 12, 30.0);

        const BuildingSummary s = ConsumptionAnalyzer::summarize(*campus.findBuilding(id));
        QCOMPARE(s.totalKwh, 40.0);
        QCOMPARE(s.averageKwh, 20.0);
        QCOMPARE(s.peakHour, 12);
        QCOMPARE(s.peakKwh, 30.0);
        QCOMPARE(s.nightPercent, 25.0);
    }

    // CP-04: top 3 del campus de ejemplo en orden descendente
    void cp04_rankingTop3() {
        const EnergyCampus campus = buildSampleCampus();
        const auto top = ConsumptionAnalyzer::ranking(campus, 3);
        QCOMPARE(top.size(), std::size_t{3});
        QVERIFY(top[0].totalKwh >= top[1].totalKwh);
        QVERIFY(top[1].totalKwh >= top[2].totalKwh);
        QCOMPARE(top[0].buildingId, 1);  // Biblioteca
        QCOMPARE(ConsumptionAnalyzer::campusTotal(campus), 2272.0);
    }

    // CP-05: limite con Advertencia y Critica (la critica primero)
    void cp05_reglaLimite() {
        EnergyCampus campus;
        const int id = campus.addBuilding("A", 10.0);
        campus.addReading(id, 10, 11.0);
        campus.addReading(id, 11, 13.0);

        const auto alerts = engine_.evaluate(campus);
        QCOMPARE(alerts.size(), std::size_t{2});
        QVERIFY(alerts[0].rule == Rule::Limit);
        QVERIFY(alerts[0].severity == Severity::Critical);
        QCOMPARE(alerts[0].value, 13.0);
        QVERIFY(alerts[1].severity == Severity::Warning);
        QCOMPARE(alerts[1].value, 11.0);
    }

    // CP-06: 120 de 260 kWh entre 00:00 y 05:59 -> alerta nocturna
    void cp06_reglaNocturna() {
        EnergyCampus campus;
        const int id = campus.addBuilding("A", 100.0);
        for (int h = 0; h <= 12; ++h) {
            campus.addReading(id, h, 20.0);
        }

        const auto alerts = engine_.evaluate(campus);
        QCOMPARE(alerts.size(), std::size_t{1});
        QVERIFY(alerts[0].rule == Rule::Night);
        QVERIFY(qAbs(alerts[0].value - 46.1538) < 0.01);
    }

    // CP-07: una lectura de 80 kWh entre lecturas de 10 kWh -> pico a las 12:00
    void cp07_reglaPico() {
        EnergyCampus campus;
        const int id = campus.addBuilding("A", 100.0);
        for (int h = 8; h <= 18; ++h) {
            campus.addReading(id, h, 10.0);
        }
        campus.addReading(id, 12, 80.0);

        const auto alerts = engine_.evaluate(campus);
        QCOMPARE(alerts.size(), std::size_t{1});
        QVERIFY(alerts[0].rule == Rule::Spike);
        QCOMPARE(alerts[0].hour, 12);
        QCOMPARE(alerts[0].value, 80.0);
    }

    // CP-08: edificio sin lecturas -> lista vacia, sin fallo
    void cp08_edificioSinLecturas() {
        EnergyCampus campus;
        const int id = campus.addBuilding("Vacio", 10.0);
        QVERIFY(engine_.evaluate(campus).empty());

        const BuildingSummary s = ConsumptionAnalyzer::summarize(*campus.findBuilding(id));
        QCOMPARE(s.totalKwh, 0.0);
        QCOMPARE(s.peakHour, -1);
    }

    // CP-09: campus de ejemplo -> 3 de 3 detectadas y 0 falsos positivos
    void cp09_deteccionCampusEjemplo() {
        const EnergyCampus campus = buildSampleCampus();
        const auto alerts = engine_.evaluate(campus);
        const DetectionMetrics m =
            Evaluation::evaluateDetection(alerts, sampleInjectedAnomalies());
        QCOMPARE(m.injected, 3);
        QCOMPARE(m.detected, 3);
        QCOMPARE(m.falsePositives, 0);
        QCOMPARE(m.detectionRate, 100.0);
        QCOMPARE(m.falsePositiveRate, 0.0);
    }

    // CP-13: benchmark pequeno -> 1680 lecturas
    void cp13_benchmarkPequeno() {
        const BenchmarkResult r = Benchmark::runAnalysisBenchmark(10, 7, 3);
        QCOMPARE(r.readings, std::size_t{1680});
        QCOMPARE(r.iterations, 3);
        QVERIFY(r.meanMs >= 0.0);
        QVERIFY_EXCEPTION_THROWN(Benchmark::runAnalysisBenchmark(0, 7, 3),
                                 std::invalid_argument);
    }

    // CP-15: 50 edificios x 30 dias -> mediana < 100 ms y memoria < 1 MB
    void cp15_benchmarkCompleto() {
        const BenchmarkResult r = Benchmark::runAnalysisBenchmark(50, 30, 5);
        QCOMPARE(r.readings, std::size_t{36000});
        QVERIFY2(r.medianMs < 100.0, qPrintable(QString("mediana = %1 ms").arg(r.medianMs)));
        QVERIFY2(r.bytes < 1024 * 1024, qPrintable(QString("bytes = %1").arg(r.bytes)));
    }
};

QTEST_APPLESS_MAIN(TestModel)
#include "test_model.moc"