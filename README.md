# EnergiaCampus (Lab 10)

Sistema orientado a objetos de monitoreo de consumo energético y detección de
anomalías en edificios de un campus universitario. Prototipo MVC en C++20 con
Qt 6 Widgets.

> **Aviso:** todos los datos son **sintéticos** (campus simulado). No son
> mediciones reales de ninguna universidad.

Curso: Tecnología de Objetos · EPIS · UNSA · Tercera unidad, Capítulo III.
Repositorio: `teo/lab10/` (evoluciona a `teo/lab11/`).

## Arquitectura

| Capa | Componente | Tecnología |
| --- | --- | --- |
| Model | `energia_model` (librería estática) | C++20 puro, sin Qt Widgets |
| View | `MainWindow` | Qt 6 Widgets |
| Controller | `AppController` | C++20 / Qt |
| Pruebas | `test_model`, `test_ui` | Qt Test + CTest |

## Requisitos

- Compilador con C++20 (g++ ≥ 11, clang ≥ 14 o MSVC 2022)
- CMake ≥ 3.21
- Qt 6 (módulos Widgets y Test)

Versiones usadas (completar):

```bash
g++ --version
cmake --version
qmake6 --version   # o: qtpaths6 --qt-query
```

## Compilar y probar (fuera del árbol)

```bash
cd teo/lab10
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
```

Si CMake no encuentra Qt, indique su ruta:

```bash
cmake -B build -DCMAKE_PREFIX_PATH=/ruta/a/Qt/6.x.x/gcc_64
```

## Ejecutar

```bash
./build/src/app/energia_app
```

## Estructura

```

src/model/   Dominio (Reading, Building, EnergyCampus, AlertEngine, ...)
src/app/     MainWindow, AppController, main.cpp
tests/       test_model.cpp, test_ui.cpp (Qt Test + CTest)
docs/        Documentacion y trazabilidad de pruebas

```

## Flujo de ramas

`main` → `feature/modelo` → `feature/vista-controlador` → `test/qt-test`
Commits con prefijos `feat`, `test`, `docs`, `fix`, `chore`.
Versión evaluada: tag `lab10-v0.1.0`.
