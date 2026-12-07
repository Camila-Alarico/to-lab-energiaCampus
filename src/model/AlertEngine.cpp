#include "AlertEngine.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

#include "AlertRules.h"
#include "ConsumptionAnalyzer.h"

AlertEngine::AlertEngine() {
    rules_.push_back(std::make_unique<LimitRule>());
    rules_.push_back(std::make_unique<NightRule>());
    rules_.push_back(std::make_unique<SpikeRule>());
}

AlertEngine::AlertEngine(std::vector<std::unique_ptr<IAlertRule>> rules)
    : rules_(std::move(rules)) {
    const bool hasNull =
        std::any_of(rules_.begin(), rules_.end(), [](const auto& r) { return r == nullptr; });
    if (hasNull) {
        throw std::invalid_argument("Las reglas no pueden ser nulas");
    }
}

void AlertEngine::addRule(std::unique_ptr<IAlertRule> rule) {
    if (!rule) {
        throw std::invalid_argument("La regla no puede ser nula");
    }
    rules_.push_back(std::move(rule));
}

void AlertEngine::appendAlerts(const Building& building, std::vector<Alert>& out) const {
    if (building.readings().empty()) {
        return;
    }
    appendAlerts(building, ConsumptionAnalyzer::summarize(building), out);
}

void AlertEngine::appendAlerts(const Building& building, const BuildingSummary& summary,
                               std::vector<Alert>& out) const {
    if (building.readings().empty()) {
        return;
    }
    for (const auto& rule : rules_) {
        rule->evaluate(building, summary, out);
    }
}

void AlertEngine::sortAlerts(std::vector<Alert>& alerts) {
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
}

std::vector<Alert> AlertEngine::evaluate(const EnergyCampus& campus) const {
    std::vector<Alert> alerts;
    for (const Building& b : campus.buildings()) {
        appendAlerts(b, alerts);
    }
    sortAlerts(alerts);
    return alerts;
}   