#include <QtTest>

#include <QFile>
#include <QTemporaryDir>
#include <cstddef>
#include <filesystem>
#include <memory>
#include <vector>

#include "Benchmark.h"
#include "CampusSourceCreator.h"
#include "CsvCampusAdapter.h"
#include "SampleCampusSource.h"

namespace {

// Creador que no logra producir nada: loadCampus() debe fallar sin lanzar excepciones.
class NullCreator final : public CampusSourceCreator {
public:
    std::unique_ptr<ICampusSource> createSource() const override { return nullptr; }
};

}  // namespace

class TestLab11Quality : public QObject {
    Q_OBJECT

private:
    static QString writeCsv(QTemporaryDir& dir) {
        const QString path = dir.filePath("campus.csv");
        QFile file(path);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            return QString();
        }
        file.write("edificio,umbral_kwh,hora,kwh\nA,10,8,5\nA,10,9,12\n");
        return path;
    }

private slots:
    // ---------- Factory Method ----------

    void creadorDeEjemploProduceFuenteDeEjemplo() {
        const SampleSourceCreator creator;
        const auto source = creator.createSource();
        QVERIFY(dynamic_cast<SampleCampusSource*>(source.get()) != nullptr);

        const auto r = creator.loadCampus();
        QVERIFY(r.ok());
        QCOMPARE(r.value().buildingCount(), std::size_t{6});
        QCOMPARE(r.value().readingCount(), std::size_t{144});
    }

    void creadorCsvProduceAdapter() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString path = writeCsv(dir);
        QVERIFY(!path.isEmpty());

        const CsvSourceCreator creator{std::filesystem::path(path.toStdWString())};
        const auto source = creator.createSource();
        QVERIFY(dynamic_cast<CsvCampusAdapter*>(source.get()) != nullptr);

        const auto r = creator.loadCampus();
        QVERIFY(r.ok());
        QCOMPARE(r.value().readingCount(), std::size_t{2});

        const CsvSourceCreator missing{
            std::filesystem::path(dir.filePath("no_existe.csv").toStdWString())};
        QVERIFY(!missing.loadCampus().ok());
    }

    void creadoresIntercambiables() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString path = writeCsv(dir);

        std::vector<std::unique_ptr<CampusSourceCreator>> creators;
        creators.push_back(std::make_unique<SampleSourceCreator>());
        creators.push_back(
            std::make_unique<CsvSourceCreator>(std::filesystem::path(path.toStdWString())));

        for (const auto& creator : creators) {
            QVERIFY(creator->loadCampus().ok());  // el cliente no conoce la clase concreta
        }
    }

    void creadorQueNoProduceNada() {
        const NullCreator creator;
        const auto r = creator.loadCampus();
        QVERIFY(!r.ok());
        QVERIFY(QString::fromStdString(r.error()).contains("No se pudo crear"));
    }

    // ---------- Mejora de memoria (I4) ----------

    void reservaDeLecturasReduceMemoria() {
        const BenchmarkResult r = Benchmark::runAnalysisBenchmark(50, 30, 1);
        QCOMPARE(r.readings, std::size_t{36000});
        // Antes de la mejora el campus ocupaba ~0.79-0.82 MB (capacidad 1024 por edificio).
        QVERIFY2(r.bytes < 650000, qPrintable(QString("bytes = %1").arg(r.bytes)));

        EnergyCampus campus;
        const int id = campus.addBuilding("A", 10.0);
        QVERIFY(campus.reserveReadings(id, 100));
        QVERIFY(!campus.reserveReadings(99, 100));
    }
};

QTEST_GUILESS_MAIN(TestLab11Quality)
#include "test_lab11_quality.moc"