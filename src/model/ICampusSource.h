#pragma once

#include "EnergyCampus.h"
#include "Result.h"

// Target del patron Adapter: cualquier fuente que sepa entregar un EnergyCampus.
class ICampusSource {
public:
    virtual ~ICampusSource() = default;

    // Devuelve el campus o un mensaje de error recuperable (sin lanzar excepciones).
    virtual Result<EnergyCampus> load() const = 0;
};