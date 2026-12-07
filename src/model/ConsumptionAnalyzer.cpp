#include "ConsumptionAnalyzer.h"

#include <algorithm>

#include "HourUtils.h"

BuildingSummary ConsumptionAnalyzer::summarize(const Building& building) {
    BuildingSummary s;
    s.buildingId = building.id();
    s.name = building.name();

    double night = 0.0;
    for (const Reading& r : building.readings()) {
        s.totalKwh += r.kwh;
        if (s.peakHour < 0 || r.kwh > s.peakKwh) {
            s.peakKwh = r.kwh;
            s.peakHour = r.hour;
        }
        if (isNightHour(r.hour)) {
            night += r.kwh;
        }
    }
    if (building.readingCount() > 0) {
        s.averageKwh = s.totalKwh / static_cast<double>(building.readingCount());
    }
    if (s.totalKwh > 0.0) {
        s.nightPercent = night / s.totalKwh * 100.0;
    }
    return s;
}

double ConsumptionAnalyzer::campusTotal(const EnergyCampus& campus) {
    double total = 0.0;
    for (const Building& b : campus.buildings()) {
        for (const Reading& r : b.readings()) {
            total += r.kwh;
        }
    }
    return total;
}

void ConsumptionAnalyzer::sortByTotal(std::vector<BuildingSummary>& list) {
    std::sort(list.begin(), list.end(),
              [](const BuildingSummary& a, const BuildingSummary& b) {
                  if (a.totalKwh != b.totalKwh) {
                      return a.totalKwh > b.totalKwh;
                  }
                  return a.buildingId < b.buildingId;
              });
}

std::vector<BuildingSummary> ConsumptionAnalyzer::ranking(const EnergyCampus& campus,
                                                          std::size_t n) {
    std::vector<BuildingSummary> list;
    list.reserve(campus.buildingCount());
    for (const Building& b : campus.buildings()) {
        list.push_back(summarize(b));
    }
    sortByTotal(list);
    if (list.size() > n) {
        list.erase(list.begin() + static_cast<std::ptrdiff_t>(n), list.end());
    }
    return list;
}