#include "AppController.h"

#include <QFileInfo>
#include <filesystem>
#include <utility>

#include "CsvCampusAdapter.h"

AppController::AppController(QObject* parent)
    : QObject(parent), campus_(buildSampleCampus()), injected_(sampleInjectedAnomalies()) {}

std::vector<BuildingSummary> AppController::summaries() const {
    return ConsumptionAnalyzer::ranking(campus_, campus_.buildingCount());
}

double AppController::campusTotal() const {
    return ConsumptionAnalyzer::campusTotal(campus_);
}

std::vector<Alert> AppController::alerts() const {
    return engine_.evaluate(campus_);
}

ActionResult AppController::registerReading(const QString& building, const QString& hour,
                                            const QString& kwh) {
    bool okBuilding = false;
    bool okHour = false;
    bool okKwh = false;
    const int id = building.trimmed().toInt(&okBuilding);
    const int h = hour.trimmed().toInt(&okHour);
    QString kwhText = kwh.trimmed();
    kwhText.replace(',', '.');
    const double value = kwhText.toDouble(&okKwh);

    if (!okBuilding || !okHour || !okKwh) {
        return {false, "Datos invalidos: escriba numeros en edificio, hora y consumo."};
    }
    if (campus_.findBuilding(id) == nullptr) {
        return {false, QString("Datos invalidos: el edificio %1 no existe.").arg(id)};
    }
    if (!campus_.addReading(id, h, value)) {
        return {false, "Datos invalidos: la hora y el consumo deben ser mayores o iguales a 0."};
    }
    emit campusChanged();
    return {true, QString("Lectura registrada: %1 kWh en el edificio %2, hora %3.")
                      .arg(QString::number(value, 'f', 2))
                      .arg(id)
                      .arg(h)};
}

ActionResult AppController::importCsv(const QString& filePath) {
    const CsvCampusAdapter adapter{std::filesystem::path(filePath.toStdWString())};
    Result<EnergyCampus> loaded = adapter.load();
    if (!loaded.ok()) {
        return {false, QString("No se pudo importar: %1").arg(QString::fromStdString(loaded.error()))};
    }

    campus_ = std::move(loaded.value());
    injected_.clear();  // datos importados: no hay anomalias de referencia
    sourceLabel_ = QString("CSV: %1").arg(QFileInfo(filePath).fileName());
    emit campusChanged();
    return {true, QString("CSV importado: %1 edificios, %2 lecturas.")
                      .arg(campus_.buildingCount())
                      .arg(campus_.readingCount())};
}

DetectionMetrics AppController::evaluateDetection() const {
    return Evaluation::evaluateDetection(engine_.evaluate(campus_), injected_);
}

BenchmarkResult AppController::runBenchmark(int buildings, int days, int iterations) const {
    return Benchmark::runAnalysisBenchmark(buildings, days, iterations);
}

void AppController::resetSample() {
    campus_ = buildSampleCampus();
    injected_ = sampleInjectedAnomalies();
    sourceLabel_ = QStringLiteral("datos simulados");
    emit campusChanged();
}