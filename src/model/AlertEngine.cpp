#include "AlertEngine.h"

#include <algorithm>

#include "ConsumptionAnalyzer.h"

std::vector<Alert> AlertEngine::evaluate(const EnergyCampus& campus) const {
    std::vector<Alert> alerts;

    for (const Building& b : campus.buildings()) {
        if (b.readings().empty()) {
            continue;
        }
        const BuildingSummary s = ConsumptionAnalyzer::summarize(b);
        const double limit = b.hourlyLimitKwh();

        for (const Reading& r : b.readings()) {
            // Regla de limite horario
            if (r.kwh > limit) {
                const Severity sev =
                    (r.kwh > limit * kCriticalFactor) ? Severity::Critical : Severity::Warning;
                alerts.push_back({b.id(), r.hour, Rule::Limit, sev, r.kwh, limit});
            }
            // Regla de pico aislado
            if (r.kwh > s.averageKwh * kSpikeFactor) {
                alerts.push_back(
                    {b.id(), r.hour, Rule::Spike, Severity::Warning, r.kwh, s.averageKwh});
            }
        }

        // Regla de consumo nocturno
        if (s.totalKwh > 0.0 && s.nightPercent > kNightPercentLimit) {
            alerts.push_back({b.id(), -1, Rule::Night, Severity::Warning, s.nightPercent,
                              kNightPercentLimit});
        }
    }

    std::sort(alerts.begin(), alerts.end(), [](const Alert& a, const Alert& b) {
        if (a.severity != b.severity) {
            return a.severity > b.severity;  // criticas primero
        }
        if (a.building != b.building) {
            return a.building < b.building;
        }
        if (a.hour != b.hour) {
            return a.hour < b.hour;
        }
        return a.rule < b.rule;
    });
    return alerts;
}