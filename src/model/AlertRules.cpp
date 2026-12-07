#include "AlertRules.h"

#include <stdexcept>

// ---------------- LimitRule ----------------

LimitRule::LimitRule(double criticalFactor) : criticalFactor_(criticalFactor) {
    if (!(criticalFactor_ >= 1.0)) {
        throw std::invalid_argument("El factor critico debe ser >= 1");
    }
}

void LimitRule::evaluate(const Building& building, const BuildingSummary& /*summary*/,
                         std::vector<Alert>& out) const {
    const double limit = building.hourlyLimitKwh();
    for (const Reading& r : building.readings()) {
        if (r.kwh > limit) {
            const Severity sev =
                (r.kwh > limit * criticalFactor_) ? Severity::Critical : Severity::Warning;
            out.push_back({building.id(), r.hour, Rule::Limit, sev, r.kwh, limit});
        }
    }
}

// ---------------- NightRule ----------------

NightRule::NightRule(double percentLimit) : percentLimit_(percentLimit) {
    if (!(percentLimit_ > 0.0 && percentLimit_ <= 100.0)) {
        throw std::invalid_argument("El limite nocturno debe estar en (0, 100]");
    }
}

void NightRule::evaluate(const Building& building, const BuildingSummary& summary,
                         std::vector<Alert>& out) const {
    if (summary.totalKwh > 0.0 && summary.nightPercent > percentLimit_) {
        out.push_back({building.id(), -1, Rule::Night, Severity::Warning, summary.nightPercent,
                       percentLimit_});
    }
}

// ---------------- SpikeRule ----------------

SpikeRule::SpikeRule(double factor) : factor_(factor) {
    if (!(factor_ > 1.0)) {
        throw std::invalid_argument("El factor de pico debe ser > 1");
    }
}

void SpikeRule::evaluate(const Building& building, const BuildingSummary& summary,
                         std::vector<Alert>& out) const {
    const double threshold = summary.averageKwh * factor_;
    for (const Reading& r : building.readings()) {
        if (r.kwh > threshold) {
            out.push_back({building.id(), r.hour, Rule::Spike, Severity::Warning, r.kwh,
                           summary.averageKwh});
        }
    }
}