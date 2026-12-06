#include <iostream>
#include <stdexcept>

#include "SampleData.h"

int main() {
    EnergyCampus campus = buildSampleCampus();

    std::cout << "Edificios: " << campus.buildingCount() << "\n";
    std::cout << "Lecturas:  " << campus.readingCount() << "\n";
    std::cout << "Bytes:     " << campus.approxBytes() << "\n";
    std::cout << "Anomalias inyectadas: " << sampleInjectedAnomalies().size() << "\n";

    // Validaciones (CP-02)
    std::cout << "hora -1:      " << campus.addReading(1, -1, 5.0) << " (esperado 0)\n";
    std::cout << "kwh -2:       " << campus.addReading(1, 3, -2.0) << " (esperado 0)\n";
    std::cout << "edificio 99:  " << campus.addReading(99, 3, 5.0) << " (esperado 0)\n";
    std::cout << "valido:       " << campus.addReading(5, 10, 7.5) << " (esperado 1)\n";
    std::cout << "lecturas:     " << campus.readingCount() << " (esperado 144, reemplaza hora 10)\n";

    try {
        campus.addBuilding("", 10.0);
    } catch (const std::invalid_argument& e) {
        std::cout << "nombre vacio: invalid_argument OK\n";
    }
    try {
        campus.addBuilding("X", 0.0);
    } catch (const std::invalid_argument& e) {
        std::cout << "umbral 0:     invalid_argument OK\n";
    }
    return 0;
}