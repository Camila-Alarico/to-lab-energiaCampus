#include "CampusSourceCreator.h"

#include "CsvCampusAdapter.h"
#include "SampleCampusSource.h"

Result<EnergyCampus> CampusSourceCreator::loadCampus() const {
    const std::unique_ptr<ICampusSource> source = createSource();
    if (!source) {
        return Result<EnergyCampus>::failure("No se pudo crear la fuente de datos.");
    }
    return source->load();
}

std::unique_ptr<ICampusSource> CsvSourceCreator::createSource() const {
    return std::make_unique<CsvCampusAdapter>(path_);
}

std::unique_ptr<ICampusSource> SampleSourceCreator::createSource() const {
    return std::make_unique<SampleCampusSource>();
}