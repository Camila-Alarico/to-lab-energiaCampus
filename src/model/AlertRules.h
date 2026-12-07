#pragma once

#include "IAlertRule.h"

// Consumo horario sobre el umbral: Advertencia, o Critica si lo supera por mas de criticalFactor.
class LimitRule final : public IAlertRule {
public:
    static constexpr double kDefaultCriticalFactor = 1.25;

    // Lanza std::invalid_argument si criticalFactor < 1.
    explicit LimitRule(double criticalFactor = kDefaultCriticalFactor);

    Rule kind() const override { return Rule::Limit; }
    std::string name() const override { return "Limite horario"; }
    void evaluate(const Building& building, const BuildingSummary& summary,
                  std::vector<Alert>& out) const override;

private:
    double criticalFactor_;
};

// Porcentaje del consumo entre 00:00 y 05:59 sobre el maximo permitido.
class NightRule final : public IAlertRule {
public:
    static constexpr double kDefaultPercentLimit = 20.0;

    // Lanza std::invalid_argument si percentLimit no esta en (0, 100].
    explicit NightRule(double percentLimit = kDefaultPercentLimit);

    Rule kind() const override { return Rule::Night; }
    std::string name() const override { return "Consumo nocturno"; }
    void evaluate(const Building& building, const BuildingSummary& summary,
                  std::vector<Alert>& out) const override;

private:
    double percentLimit_;
};

// Lectura mayor que 'factor' veces el promedio del edificio.
class SpikeRule final : public IAlertRule {
public:
    static constexpr double kDefaultFactor = 2.0;

    // Lanza std::invalid_argument si factor <= 1.
    explicit SpikeRule(double factor = kDefaultFactor);

    Rule kind() const override { return Rule::Spike; }
    std::string name() const override { return "Pico aislado"; }
    void evaluate(const Building& building, const BuildingSummary& summary,
                  std::vector<Alert>& out) const override;

private:
    double factor_;
};