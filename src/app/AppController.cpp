#include "AppController.h"

#include <QFileInfo>
#include <filesystem>
#include <utility>

#include "CsvCampusAdapter.h"
#include "ParallelStrategy.h"
#include "SequentialStrategy.h"

AppController::AppController(QObject* parent)
    : QObject(parent),
      campus_(buildSampleCampus()),
      injected_(sampleInjectedAnomalies()),
      strategy_(std::make_unique<SequentialStrategy>()) {}

AnalysisResult AppController::analyze() const {
    return strategy_->analyze(campus_, engine_);
}

std::vector<BuildingSummary> AppController::summaries() const {
    return analyze().summaries;
}

double AppController::campusTotal() const {
    return analyze().campusTotalKwh;
}

std::vector<Alert> AppController::alerts() const {
    return analyze().alerts;
}

void AppController::setParallel(bool enabled) {
    parallel_ = enabled;
    if (enabled) {
        strategy_ = std::make_unique<ParallelStrategy>();
    } else {
        strategy_ = std::make_unique<SequentialStrategy>();
    }
}

QString AppController::strategyName() const {
    return QString::fromStdString(strategy_->name());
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
    injected_.clear();
    sourceLabel_ = QString("CSV: %1").arg(QFileInfo(filePath).fileName());
    emit campusChanged();
    return {true, QString("CSV importado: %1 edificios, %2 lecturas.")
                      .arg(campus_.buildingCount())
                      .arg(campus_.readingCount())};
}

DetectionMetrics AppController::evaluateDetection() const {
    return Evaluation::evaluateDetection(analyze().alerts, injected_);
}

BenchmarkResult AppController::runBenchmark(int buildings, int days, int iterations) const {
    return Benchmark::runAnalysisBenchmark(buildings, days, iterations);
}

std::vector<StrategyBenchmarkResult> AppController::compareStrategies() const {
    const std::pair<int, int> scenarios[] = {{50, 30}, {200, 90}, {500, 365}};
    std::vector<StrategyBenchmarkResult> results;
    for (const auto& [buildings, days] : scenarios) {
        results.push_back(StrategyBenchmark::run(buildings, days, 5));
    }
    return results;
}

void AppController::resetSample() {
    campus_ = buildSampleCampus();
    injected_ = sampleInjectedAnomalies();
    sourceLabel_ = QStringLiteral("datos simulados");
    emit campusChanged();
}