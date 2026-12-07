#pragma once

#include <filesystem>
#include <istream>

#include "ICampusSource.h"

// Adapter: convierte un archivo CSV (edificio,umbral_kwh,hora,kwh) en un EnergyCampus.
class CsvCampusAdapter final : public ICampusSource {
public:
    explicit CsvCampusAdapter(std::filesystem::path path) : path_(std::move(path)) {}

    Result<EnergyCampus> load() const override;

    // Parsea desde cualquier flujo (se usa tambien en las pruebas con std::istringstream).
    static Result<EnergyCampus> parse(std::istream& in);

private:
    std::filesystem::path path_;
};