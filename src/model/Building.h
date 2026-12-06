#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "Reading.h"

class Building {
public:
    // Lanza std::invalid_argument si el nombre esta vacio o el umbral es <= 0.
    Building(int id, std::string name, double hourlyLimitKwh);

    int id() const { return id_; }
    const std::string& name() const { return name_; }
    double hourlyLimitKwh() const { return hourlyLimitKwh_; }
    const std::vector<Reading>& readings() const { return readings_; }
    std::size_t readingCount() const { return readings_.size(); }

    // Devuelve false si hour < 0 o kwh < 0 (o no es un numero finito).
    // Si la hora ya existe, reemplaza el valor. Mantiene el orden por hora.
    bool addReading(int hour, double kwh);

private:
    int id_;
    std::string name_;
    double hourlyLimitKwh_;
    std::vector<Reading> readings_;
};