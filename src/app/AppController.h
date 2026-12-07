#pragma once

#include <QObject>
#include <QString>
#include <memory>
#include <vector>

#include "AlertEngine.h"
#include "AnalysisResult.h"
#include "Benchmark.h"
#include "ConsumptionAnalyzer.h"
#include "EnergyCampus.h"
#include "Evaluation.h"
#include "IAnalysisStrategy.h"
#include "SampleData.h"
#include "StrategyBenchmark.h"

class CampusSourceCreator;

struct ActionResult {
    bool ok = false;
    QString message;
};
using RegisterResult = ActionResult;

class AppController : public QObject {
    Q_OBJECT
public:
    explicit AppController(QObject* parent = nullptr);

    const EnergyCampus& campus() const { return campus_; }

    AnalysisResult analyze() const;
    std::vector<BuildingSummary> summaries() const;
    double campusTotal() const;
    std::vector<Alert> alerts() const;

    void setParallel(bool enabled);
    bool isParallel() const { return parallel_; }
    QString strategyName() const;

    ActionResult registerReading(const QString& building, const QString& hour, const QString& kwh);
    ActionResult importCsv(const QString& filePath);

    bool hasReference() const { return !injected_.empty(); }
    const QString& sourceLabel() const { return sourceLabel_; }

    DetectionMetrics evaluateDetection() const;
    BenchmarkResult runBenchmark(int buildings = 50, int days = 30, int iterations = 5) const;
    std::vector<StrategyBenchmarkResult> compareStrategies() const;

    void resetSample();

signals:
    void campusChanged();

private:
    ActionResult applySource(const CampusSourceCreator& creator, const QString& label,
                             std::vector<InjectedAnomaly> reference, const QString& okPrefix);

    EnergyCampus campus_;
    AlertEngine engine_;
    std::vector<InjectedAnomaly> injected_;
    std::unique_ptr<IAnalysisStrategy> strategy_;
    QString sourceLabel_ = QStringLiteral("datos simulados");
    bool parallel_ = false;
};