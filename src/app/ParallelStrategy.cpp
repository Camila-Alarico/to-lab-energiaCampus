#include "ParallelStrategy.h"

#include <QFuture>
#include <QThread>
#include <QtConcurrent>
#include <string>
#include <vector>

namespace {

struct BuildingResult {
    BuildingSummary summary;
    std::vector<Alert> alerts;
};

}  // namespace

ParallelStrategy::ParallelStrategy(int threadCount) {
    pool_.setMaxThreadCount(threadCount > 0 ? threadCount : QThread::idealThreadCount());
}

std::string ParallelStrategy::name() const {
    return "Paralela (" + std::to_string(threadCount()) + " hilos)";
}

AnalysisResult ParallelStrategy::analyze(const EnergyCampus& campus,
                                         const AlertEngine& engine) const {
    const std::vector<Building>& buildings = campus.buildings();

    // Map
    QFuture<BuildingResult> future = QtConcurrent::mapped(
        &pool_, buildings.begin(), buildings.end(), [&engine](const Building& b) {
            BuildingResult r;
            r.summary = ConsumptionAnalyzer::summarize(b);
            engine.appendAlerts(b, r.summary, r.alerts);
            return r;
        });
    future.waitForFinished();

    // Reduce (mismo orden y mismas operaciones que SequentialStrategy)
    AnalysisResult result;
    result.summaries.reserve(buildings.size());
    for (const BuildingResult& r : future.results()) {
        result.campusTotalKwh += r.summary.totalKwh;
        result.alerts.insert(result.alerts.end(), r.alerts.begin(), r.alerts.end());
        result.summaries.push_back(r.summary);
    }

    ConsumptionAnalyzer::sortByTotal(result.summaries);
    AlertEngine::sortAlerts(result.alerts);
    return result;
}