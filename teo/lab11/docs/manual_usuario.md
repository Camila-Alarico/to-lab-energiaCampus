# Manual de usuario — EnergiaCampus (v1.0.0)

Aplicación de escritorio para monitorear el consumo energético por edificio de un campus universitario, importar lecturas desde archivos CSV, detectar anomalías mediante reglas configurables y comparar el rendimiento entre análisis secuencial y paralelo.

---

## 1. Requisitos y compilación (Windows 11)

- **Compilador:** MinGW-w64 `g++` 13.1.0 (estándar C++20)
- **Sistema de construcción:** CMake 3.30.5 o superior
- **Framework:** Qt 6.12.0 (módulos `Widgets`, `Test` y `Concurrent`)

Desde Símbolo del sistema (`cmd`), en la raíz del repositorio:

```cmd
set PATH=C:\Qt\Tools\CMake_64\bin;C:\Qt\Tools\mingw1310_64\bin;C:\Qt\6.12.0\mingw_64\bin;%PATH%
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
build\src\app\energia_app.exe