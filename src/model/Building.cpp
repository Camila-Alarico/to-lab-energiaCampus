#include "Building.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

Building::Building(int id, std::string name, double hourlyLimitKwh)
    : id_(id), name_(std::move(name)), hourlyLimitKwh_(hourlyLimitKwh) {
    const bool blank = std::all_of(name_.begin(), name_.end(),
                                   [](unsigned char c) { return std::isspace(c) != 0; });
    if (blank) {
        throw std::invalid_argument("El nombre del edificio no puede estar vacio");
    }
    if (!std::isfinite(hourlyLimitKwh_) || hourlyLimitKwh_ <= 0.0) {
        throw std::invalid_argument("El umbral horario debe ser mayor que cero");
    }
}

bool Building::addReading(int hour, double kwh) {
    if (hour < 0 || !std::isfinite(kwh) || kwh < 0.0) {
        return false;
    }
    auto it = std::lower_bound(readings_.begin(), readings_.end(), hour,
                               [](const Reading& r, int h) { return r.hour < h; });
    if (it != readings_.end() && it->hour == hour) {
        it->kwh = kwh;  // reemplaza la lectura de la misma hora
    } else {
        readings_.insert(it, Reading{hour, kwh});
    }
    return true;
}