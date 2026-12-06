#include "Evaluation.h"

#include <set>
#include <utility>

DetectionMetrics Evaluation::evaluateDetection(const std::vector<Alert>& alerts,
                                               const std::vector<InjectedAnomaly>& injected) {
    using Pair = std::pair<int, Rule>;

    std::set<Pair> alertSet;
    for (const Alert& a : alerts) {
        alertSet.insert({a.building, a.rule});
    }
    std::set<Pair> injectedSet;
    for (const InjectedAnomaly& i : injected) {
        injectedSet.insert({i.building, i.rule});
    }

    DetectionMetrics m;
    m.injected = static_cast<int>(injectedSet.size());
    m.alertPairs = static_cast<int>(alertSet.size());
    for (const Pair& p : injectedSet) {
        if (alertSet.count(p) > 0) {
            ++m.detected;
        }
    }
    m.falsePositives = m.alertPairs - m.detected;

    if (m.injected > 0) {
        m.detectionRate = 100.0 * m.detected / m.injected;
    }
    if (m.alertPairs > 0) {
        m.falsePositiveRate = 100.0 * m.falsePositives / m.alertPairs;
    }
    return m;
}