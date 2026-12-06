#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "Building.h"

class EnergyCampus {
public:
    // Devuelve el id asignado (1, 2, 3...). Lanza std::invalid_argument si los datos son invalidos.
    int addBuilding(const std::string& name, double hourlyLimitKwh);

    // false si el edificio no existe, hour < 0 o kwh < 0. No modifica nada en ese caso.
    bool addReading(int buildingId, int hour, double kwh);

    // nullptr si no existe.
    const Building* findBuilding(int buildingId) const;

    const std::vector<Building>& buildings() const { return buildings_; }
    std::size_t buildingCount() const { return buildings_.size(); }
    std::size_t readingCount() const;

    // Estimacion de memoria ocupada (indicador I4).
    std::size_t approxBytes() const;

private:
    std::vector<Building> buildings_;
};