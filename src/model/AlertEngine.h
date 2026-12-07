#pragma once

#include <cstddef>
#include <memory>
#include <vector>

#include "Alert.h"
#include "Building.h"
#include "EnergyCampus.h"
#include "IAlertRule.h"

// Motor de alertas: posee sus reglas (std::unique_ptr) y las aplica por polimorfismo.
// Agregar una regla nueva no exige modificar esta clase (abierto/cerrado).
class AlertEngine {
public:
    // Reglas por defecto: limite, nocturna y pico.
    AlertEngine();

    // Reglas personalizadas. Lanza std::invalid_argument si alguna es nula.
    explicit AlertEngine(std::vector<std::unique_ptr<IAlertRule>> rules);

    // Lanza std::invalid_argument si la regla es nula.
    void addRule(std::unique_ptr<IAlertRule> rule);
    std::size_t ruleCount() const { return rules_.size(); }

    // Criticas primero; luego por edificio, hora y regla.
    std::vector<Alert> evaluate(const EnergyCampus& campus) const;

    // Alertas de un solo edificio, sin ordenar (la usaran las estrategias de analisis).
    void appendAlerts(const Building& building, std::vector<Alert>& out) const;

        // Igual que la anterior, reutilizando un resumen ya calculado (evita recalcularlo).
    void appendAlerts(const Building& building, const BuildingSummary& summary,
                      std::vector<Alert>& out) const;
                      
    // Orden canonico de las alertas.
    static void sortAlerts(std::vector<Alert>& alerts);

private:
    std::vector<std::unique_ptr<IAlertRule>> rules_;
};