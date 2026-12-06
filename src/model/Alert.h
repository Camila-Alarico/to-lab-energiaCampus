#pragma once

#include "Rule.h"

enum class Severity { Warning = 0, Critical = 1 };

struct Alert {
    int building = 0;
    int hour = -1;  // indice de hora; -1 en la regla nocturna (aplica a todo el dia)
    Rule rule = Rule::Limit;
    Severity severity = Severity::Warning;
    double value = 0.0;      // kWh (limite y pico) o % nocturno
    double reference = 0.0;  // umbral, promedio o limite porcentual
};