#include "SampleCampusSource.h"

#include "SampleData.h"

Result<EnergyCampus> SampleCampusSource::load() const {
    return Result<EnergyCampus>::success(buildSampleCampus());
}