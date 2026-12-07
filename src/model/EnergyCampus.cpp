#include "EnergyCampus.h"

#include <utility>

int EnergyCampus::addBuilding(std::string name, double hourlyLimitKwh) {
    const int id = static_cast<int>(buildings_.size()) + 1;
    buildings_.emplace_back(id, std::move(name), hourlyLimitKwh);
    return id;
}

bool EnergyCampus::addReading(int buildingId, int hour, double kwh) {
    if (buildingId < 1 || buildingId > static_cast<int>(buildings_.size())) {
        return false;
    }
    return buildings_[static_cast<std::size_t>(buildingId - 1)].addReading(hour, kwh);
}

bool EnergyCampus::reserveReadings(int buildingId, std::size_t count) {
    if (buildingId < 1 || buildingId > static_cast<int>(buildings_.size())) {
        return false;
    }
    buildings_[static_cast<std::size_t>(buildingId - 1)].reserveReadings(count);
    return true;
}

const Building* EnergyCampus::findBuilding(int id) const {
    if (id < 1 || id > static_cast<int>(buildings_.size())) {
        return nullptr;
    }
    return &buildings_[static_cast<std::size_t>(id - 1)];
}

std::size_t EnergyCampus::readingCount() const {
    std::size_t total = 0;
    for (const Building& b : buildings_) {
        total += b.readingCount();
    }
    return total;
}

std::size_t EnergyCampus::approxBytes() const {
    std::size_t bytes = sizeof(*this) + buildings_.capacity() * sizeof(Building);
    for (const Building& b : buildings_) {
        bytes += b.name().capacity();
        bytes += b.readings().capacity() * sizeof(Reading);
    }
    return bytes;
}