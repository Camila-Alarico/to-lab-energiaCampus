#include "SampleData.h"

#include <array>

namespace {

using Day = std::array<double, 24>;

void loadDay(EnergyCampus& campus, int id, const Day& day) {
    for (int h = 0; h < 24; ++h) {
        campus.addReading(id, h, day[static_cast<std::size_t>(h)]);
    }
}

}  // namespace

EnergyCampus buildSampleCampus() {
    EnergyCampus campus;

    const int biblioteca = campus.addBuilding("Biblioteca", 40.0);
    const int labs = campus.addBuilding("Laboratorios de computo", 35.0);
    const int auditorio = campus.addBuilding("Auditorio", 70.0);
    const int comedor = campus.addBuilding("Comedor", 50.0);
    const int facultad = campus.addBuilding("Facultad de Ingenieria", 60.0);
    const int oficinas = campus.addBuilding("Oficinas administrativas", 30.0);

    // Anomalia de limite: 46 kWh a las 19:00 (umbral 40).
    loadDay(campus, biblioteca,
            {8, 8, 8, 8, 8, 8, 14, 22, 30, 34, 36, 36, 32, 34, 36, 38, 38, 36, 34, 46,
             30, 22, 12, 8});

    // Anomalia nocturna: equipos encendidos de madrugada (~25.7 % entre 00:00 y 05:59).
    loadDay(campus, labs,
            {12, 12, 12, 12, 12, 12, 8, 10, 14, 14, 14, 14, 12, 12, 14, 14, 14, 14, 12, 10,
             8, 8, 8, 8});

    // Anomalia de pico: 65 kWh a las 15:00, muy por encima de su promedio.
    loadDay(campus, auditorio,
            {2, 2, 2, 2, 2, 2, 4, 4, 6, 10, 10, 12, 12, 10, 10, 65, 12, 10, 12, 16,
             16, 10, 4, 2});

    // Edificios normales (sin anomalias).
    loadDay(campus, comedor,
            {4, 4, 4, 4, 4, 4, 12, 24, 22, 16, 18, 26, 30, 30, 24, 18, 18, 22, 28, 28,
             24, 14, 8, 6});
    loadDay(campus, facultad,
            {6, 6, 6, 6, 6, 6, 10, 25, 38, 42, 44, 44, 38, 30, 40, 44, 42, 36, 30, 24,
             14, 10, 6, 5});
    loadDay(campus, oficinas,
            {5, 5, 5, 5, 5, 5, 4, 10, 14, 16, 16, 16, 16, 16, 16, 16, 16, 12, 8, 4,
             3, 2, 2, 2});

    return campus;
}

std::vector<InjectedAnomaly> sampleInjectedAnomalies() {
    return {
        {1, Rule::Limit},  // Biblioteca
        {2, Rule::Night},  // Laboratorios de computo
        {3, Rule::Spike},  // Auditorio
    };
}