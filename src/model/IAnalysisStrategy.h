#pragma once

#include <string>

#include "AlertEngine.h"
#include "AnalysisResult.h"
#include "EnergyCampus.h"

// Strategy: forma de recorrer el campus para obtener resumen y alertas.
// Todas las estrategias deben devolver exactamente el mismo AnalysisResult.
class IAnalysisStrategy {
public:
    virtual ~IAnalysisStrategy() = default;

    virtual std::string name() const = 0;
    virtual AnalysisResult analyze(const EnergyCampus& campus, const AlertEngine& engine) const = 0;
};