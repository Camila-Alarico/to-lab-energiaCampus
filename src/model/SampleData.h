#pragma once

#include <vector>

#include "EnergyCampus.h"
#include "Rule.h"

// Campus simulado: 6 edificios x 24 lecturas horarias (datos sinteticos).
// Ids: 1 Biblioteca, 2 Laboratorios de computo, 3 Auditorio,
//      4 Comedor, 5 Facultad de Ingenieria, 6 Oficinas administrativas.
EnergyCampus buildSampleCampus();

// Anomalias inyectadas (referencia): limite en Biblioteca (19:00),
// nocturna en Laboratorios de computo, pico en Auditorio (15:00).
std::vector<InjectedAnomaly> sampleInjectedAnomalies();