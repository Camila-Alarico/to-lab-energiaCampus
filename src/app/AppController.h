#pragma once

#include <QObject>
#include <QString>
#include <vector>

#include "AlertEngine.h"
#include "Benchmark.h"
#include "ConsumptionAnalyzer.h"
#include "EnergyCampus.h"
#include "Evaluation.h"
#include "SampleData.h"

struct RegisterResult {
    bool ok = false;
    QString message;
};

// Controlador: unico punto de acceso de la vista al modelo.
class AppController : public QObject {
    Q_OBJECT
public:
    explicit AppController(QObject* parent = nullptr);

    const EnergyCampus& campus() const { return campus_; }
    std::vector<BuildingSummary> summaries() const;  // ranking completo
    double campusTotal() const;
    std::vector<Alert> alerts() const;

    // Recibe texto crudo del formulario, lo valida y registra la lectura (RF4).
    RegisterResult registerReading(const QString& building, const QString& hour,
                                   const QString& kwh);

    DetectionMetrics evaluateDetection() const;  // RF5
    BenchmarkResult runBenchmark(int buildings = 50, int days = 30, int iterations = 5) const;

    void resetSample();

signals:
    void campusChanged();

private:
    EnergyCampus campus_;
    AlertEngine engine_;
    std::vector<InjectedAnomaly> injected_;
};