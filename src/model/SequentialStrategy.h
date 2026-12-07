#pragma once

#include "IAnalysisStrategy.h"

class SequentialStrategy final : public IAnalysisStrategy {
public:
    std::string name() const override { return "Secuencial"; }
    AnalysisResult analyze(const EnergyCampus& campus, const AlertEngine& engine) const override;
};