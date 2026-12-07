#pragma once

#include <string>
#include <vector>

#include "Alert.h"
#include "Building.h"
#include "ConsumptionAnalyzer.h"

// Interfaz de una regla de alerta. Las reglas no tienen estado mutable:
// evaluate() es const y se puede llamar desde varios hilos.
class IAlertRule {
public:
    virtual ~IAlertRule() = default;

    virtual Rule kind() const = 0;
    virtual std::string name() const = 0;

    // Agrega a 'out' las alertas de este edificio. 'summary' ya esta calculado.
    virtual void evaluate(const Building& building, const BuildingSummary& summary,
                          std::vector<Alert>& out) const = 0;
};