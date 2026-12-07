#pragma once

#include <QThreadPool>

#include "IAnalysisStrategy.h"

// Estrategia paralela (map-reduce con Qt Concurrent):
//  - map: una tarea por edificio, sin estado compartido mutable;
//  - reduce: el hilo que llama junta los resultados en orden de edificio.
class ParallelStrategy final : public IAnalysisStrategy {
public:
    // threadCount = 0 usa QThread::idealThreadCount().
    explicit ParallelStrategy(int threadCount = 0);

    std::string name() const override;
    int threadCount() const { return pool_.maxThreadCount(); }
    AnalysisResult analyze(const EnergyCampus& campus, const AlertEngine& engine) const override;

private:
    mutable QThreadPool pool_;  // pool propio: no interfiere con el global
};