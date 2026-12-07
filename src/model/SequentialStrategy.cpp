#include "SequentialStrategy.h"

#include <utility>

AnalysisResult SequentialStrategy::analyze(const EnergyCampus& campus,
                                           const AlertEngine& engine) const {
    AnalysisResult result;
    result.summaries.reserve(campus.buildingCount());

    for (const Building& b : campus.buildings()) {
        BuildingSummary s = ConsumptionAnalyzer::summarize(b);
        result.campusTotalKwh += s.totalKwh;
        engine.appendAlerts(b, s, result.alerts);
        result.summaries.push_back(std::move(s));
    }

    ConsumptionAnalyzer::sortByTotal(result.summaries);
    AlertEngine::sortAlerts(result.alerts);
    return result;
}