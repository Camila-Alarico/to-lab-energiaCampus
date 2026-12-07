#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "Reading.h"

class Building {
public:
    Building(int id, std::string name, double hourlyLimitKwh);

    int id() const { return id_; }
    const std::string& name() const { return name_; }
    double hourlyLimitKwh() const { return hourlyLimitKwh_; }
    const std::vector<Reading>& readings() const { return readings_; }
    std::size_t readingCount() const { return readings_.size(); }

    // Ordena por hora. Si la hora ya existe, reemplaza el consumo.
    // Devuelve false si hour < 0 o kwh < 0 (o no finito).
    bool addReading(int hour, double kwh);

    // Reserva memoria para 'count' lecturas (evita el crecimiento por duplicacion del vector).
    void reserveReadings(std::size_t count) { readings_.reserve(count); }

    double totalKwh() const;

private:
    int id_;
    std::string name_;
    double hourlyLimitKwh_;
    std::vector<Reading> readings_;
};