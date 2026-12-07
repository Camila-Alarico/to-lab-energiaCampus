#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "Building.h"

class EnergyCampus {
public:
    // Asigna ids consecutivos desde 1. Lanza std::invalid_argument si el nombre esta vacio
    // o el umbral no es positivo.
    int addBuilding(std::string name, double hourlyLimitKwh);

    bool addReading(int buildingId, int hour, double kwh);

    // Reserva memoria de lecturas en un edificio; false si el edificio no existe.
    bool reserveReadings(int buildingId, std::size_t count);

    const std::vector<Building>& buildings() const { return buildings_; }
    const Building* findBuilding(int id) const;

    std::size_t buildingCount() const { return buildings_.size(); }
    std::size_t readingCount() const;
    std::size_t approxBytes() const;

private:
    std::vector<Building> buildings_;
};