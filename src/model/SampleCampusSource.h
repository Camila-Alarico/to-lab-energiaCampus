#pragma once

#include "ICampusSource.h"

// Fuente que entrega el campus simulado (SampleData).
class SampleCampusSource final : public ICampusSource {
public:
    Result<EnergyCampus> load() const override;
};