#pragma once

#include <filesystem>
#include <memory>
#include <utility>

#include "EnergyCampus.h"
#include "ICampusSource.h"
#include "Result.h"

// Factory Method. El Creator declara createSource(); cada ConcreteCreator decide
// que fuente concreta construye. loadCampus() usa el producto sin conocer su clase.
class CampusSourceCreator {
public:
    virtual ~CampusSourceCreator() = default;

    virtual std::unique_ptr<ICampusSource> createSource() const = 0;  // factory method

    Result<EnergyCampus> loadCampus() const;
};

class CsvSourceCreator final : public CampusSourceCreator {
public:
    explicit CsvSourceCreator(std::filesystem::path path) : path_(std::move(path)) {}
    std::unique_ptr<ICampusSource> createSource() const override;

private:
    std::filesystem::path path_;
};

class SampleSourceCreator final : public CampusSourceCreator {
public:
    std::unique_ptr<ICampusSource> createSource() const override;
};