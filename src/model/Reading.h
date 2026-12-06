#pragma once

// Lectura horaria de consumo.
// hour: indice de hora desde el inicio (0 = dia 1 a las 00:00; 24 = dia 2 a las 00:00).
struct Reading {
    int hour = 0;
    double kwh = 0.0;
};