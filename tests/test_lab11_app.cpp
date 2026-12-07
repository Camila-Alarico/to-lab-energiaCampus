#include <QtTest>

#include <QFile>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <cstddef>
#include <sstream>
#include <stdexcept>
#include <string>

#include "AlertEngine.h"
#include "AppController.h"
#include "CsvCampusAdapter.h"
#include "ParallelStrategy.h"
#include "SampleData.h"
#include "SequentialStrategy.h"
#include "StrategyBenchmark.h"

namespace {

// Campus con muchas alertas (30 edificios x 3 dias) para que la comparacion sea exigente.
EnergyCampus buildBusyCampus() {
    EnergyCampus campus;
    for (int b = 0; b < 30; ++b) {
        const int id = campus.addBuilding("Edificio " + std::to_string(b + 1), 10.0 + (b % 3));
        for (int h = 0; h < 72; ++h) {
            campus.addReading(id, h, static_cast<double>((b * 37 + h * 11) % 23));
        }
    }
    return campus;
}

QString writeFile(QTemporaryDir& dir, const QString& name, const QByteArray& content) {
    const QString path = dir.filePath(name);
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return QString();
    }
    file.write(content);
    return path;
}

}  // namespace

class TestLab11App : public QObject {
    Q_OBJECT

private slots:
    // ---------- Equivalencia Strategy ----------

    void equivalenciaCampusEjemplo() {
        const EnergyCampus campus = buildSampleCampus();
        const AlertEngine engine;
        const AnalysisResult seq = SequentialStrategy().analyze(campus, engine);
        const AnalysisResult par = ParallelStrategy(4).analyze(campus, engine);

        QCOMPARE(seq.alerts.size(), std::size_t{3});
        QVERIFY(seq == par);
    }

    void equivalenciaConVariosHilos_data() {
        QTest::addColumn<int>("hilos");
        QTest::newRow("1 hilo") << 1;
        QTest::newRow("2 hilos") << 2;
        QTest::newRow("4 hilos") << 4;
        QTest::newRow("8 hilos") << 8;
    }

    void equivalenciaConVariosHilos() {
        QFETCH(int, hilos);
        const EnergyCampus campus = buildBusyCampus();
        const AlertEngine engine;

        const AnalysisResult seq = SequentialStrategy().analyze(campus, engine);
        QVERIFY(seq.alerts.size() > 100);

        const ParallelStrategy par(hilos);
        QCOMPARE(par.threadCount(), hilos);
        QVERIFY(par.analyze(campus, engine) == seq);  // mismos resumenes, total y alertas
    }

    void equivalenciaCsvImportado() {
        std::istringstream in(
            "edificio,umbral_kwh,hora,kwh\n"
            "Biblioteca,40,8,30\nBiblioteca,40,9,34\nBiblioteca,40,10,36\n"
            "Biblioteca,40,11,46\nBiblioteca,40,12,32\n"
            "Laboratorio,35,8,14\nLaboratorio,35,9,15\nLaboratorio,35,10,14\n"
            "Laboratorio,35,11,16\nLaboratorio,35,12,15\n"
            "Auditorio,70,8,4\nAuditorio,70,9,5\nAuditorio,70,10,60\n"
            "Auditorio,70,11,5\nAuditorio,70,12,4\n");
        const auto loaded = CsvCampusAdapter::parse(in);
        QVERIFY(loaded.ok());

        const AlertEngine engine;
        const AnalysisResult seq = SequentialStrategy().analyze(loaded.value(), engine);
        const AnalysisResult par = ParallelStrategy(3).analyze(loaded.value(), engine);
        QCOMPARE(seq.alerts.size(), std::size_t{2});  // limite en Biblioteca y pico en Auditorio
        QVERIFY(seq == par);
    }

    void campusVacio() {
        const EnergyCampus campus;
        const AlertEngine engine;
        const AnalysisResult seq = SequentialStrategy().analyze(campus, engine);
        const AnalysisResult par = ParallelStrategy(4).analyze(campus, engine);
        QVERIFY(seq.alerts.empty());
        QVERIFY(seq.summaries.empty());
        QVERIFY(seq == par);
    }

    // Control de carreras: 30 ejecuciones paralelas deben dar siempre el mismo resultado.
    void resultadoRepetibleSinCarreras() {
        const EnergyCampus campus = buildBusyCampus();
        const AlertEngine engine;
        const ParallelStrategy par(8);

        const AnalysisResult first = par.analyze(campus, engine);
        for (int i = 0; i < 30; ++i) {
            QVERIFY(par.analyze(campus, engine) == first);
        }
    }

    void nombresDeEstrategia() {
        QVERIFY(SequentialStrategy().name() == "Secuencial");
        QVERIFY(ParallelStrategy(3).name().find("3 hilos") != std::string::npos);
    }

    // ---------- Controlador ----------

    void controladorCambiaDeEstrategia() {
        AppController ctrl;
        const auto alertsSeq = ctrl.alerts();
        const auto summariesSeq = ctrl.summaries();
        QVERIFY(!ctrl.isParallel());
        QVERIFY(ctrl.strategyName().contains("Secuencial"));

        ctrl.setParallel(true);
        QVERIFY(ctrl.isParallel());
        QVERIFY(ctrl.strategyName().contains("Paralela"));
        QVERIFY(ctrl.alerts() == alertsSeq);
        QVERIFY(ctrl.summaries() == summariesSeq);

        ctrl.setParallel(false);
        QVERIFY(ctrl.strategyName().contains("Secuencial"));
    }

    void controladorImportaCsvValidoEInvalido() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString good =
            writeFile(dir, "ok.csv", "edificio,umbral_kwh,hora,kwh\nA,10,8,5\nA,10,9,12\n");
        const QString bad = writeFile(dir, "mal.csv", "edificio,umbral_kwh,hora,kwh\nA,10,0,abc\n");
        QVERIFY(!good.isEmpty() && !bad.isEmpty());

        AppController ctrl;
        QSignalSpy spy(&ctrl, &AppController::campusChanged);

        // CSV invalido: error recuperable, el campus no cambia
        const ActionResult failed = ctrl.importCsv(bad);
        QVERIFY(!failed.ok);
        QVERIFY(failed.message.contains("Linea 2"));
        QCOMPARE(ctrl.campus().readingCount(), std::size_t{144});
        QVERIFY(ctrl.hasReference());
        QCOMPARE(spy.count(), 0);

        // CSV valido: reemplaza el campus y ya no hay referencia de anomalias
        const ActionResult ok = ctrl.importCsv(good);
        QVERIFY(ok.ok);
        QCOMPARE(ctrl.campus().buildingCount(), std::size_t{1});
        QVERIFY(!ctrl.hasReference());
        QCOMPARE(spy.count(), 1);

        const auto alerts = ctrl.alerts();  // 12 kWh > umbral 10 -> una alerta de limite
        QCOMPARE(alerts.size(), std::size_t{1});
        QVERIFY(alerts[0].rule == Rule::Limit);

        // Restaurar vuelve al campus de ejemplo con su referencia
        ctrl.resetSample();
        QCOMPARE(ctrl.campus().readingCount(), std::size_t{144});
        QVERIFY(ctrl.hasReference());
    }

    // ---------- Benchmark comparativo ----------

    void benchmarkComparativoPequeno() {
        const StrategyBenchmarkResult r = StrategyBenchmark::run(20, 5, 2, 2);
        QCOMPARE(r.readings, std::size_t{2400});
        QCOMPARE(r.threads, 2);
        QVERIFY(r.equivalent);
        QVERIFY(r.sequentialMs >= 0.0);
        QVERIFY(r.parallelMs >= 0.0);

        QVERIFY_EXCEPTION_THROWN(StrategyBenchmark::run(0, 5, 2), std::invalid_argument);
    }
};

QTEST_GUILESS_MAIN(TestLab11App)
#include "test_lab11_app.moc"