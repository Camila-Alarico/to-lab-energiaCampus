#pragma once

// Tipos de regla de alerta (se usa en SampleData ahora y en AlertEngine en el paso 3).
enum class Rule { Limit, Night, Spike };

// Anomalia inyectada: referencia para evaluar la deteccion (RF5).
struct InjectedAnomaly {
    int building = 0;
    Rule rule = Rule::Limit;
};