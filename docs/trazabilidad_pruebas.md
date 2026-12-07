# Trazabilidad de pruebas (Lab 10)

| CP | Verifica | Prueba | Archivo | Tipo |
| --- | --- | --- | --- | --- |
| CP-01 | Orden y reemplazo de lecturas | `cp01_lecturasOrdenadasYReemplazo` | tests/test_model.cpp | Automatizada |
| CP-02 | Validaciones y excepciones | `cp02_validaciones` | tests/test_model.cpp | Automatizada |
| CP-03 | Resumen de un edificio | `cp03_resumenEdificio` | tests/test_model.cpp | Automatizada |
| CP-04 | Ranking top 3 | `cp04_rankingTop3` | tests/test_model.cpp | Automatizada |
| CP-05 | Regla de limite (Advertencia/Critica) | `cp05_reglaLimite` | tests/test_model.cpp | Automatizada |
| CP-06 | Regla nocturna | `cp06_reglaNocturna` | tests/test_model.cpp | Automatizada |
| CP-07 | Regla de pico | `cp07_reglaPico` | tests/test_model.cpp | Automatizada |
| CP-08 | Edificio sin lecturas | `cp08_edificioSinLecturas` | tests/test_model.cpp | Automatizada |
| CP-09 | Deteccion 3/3, 0 falsos positivos | `cp09_deteccionCampusEjemplo` | tests/test_model.cpp | Automatizada |
| CP-10 | Flujo Vista-Controlador-Modelo (alertas) | `cp10_verAlertas` | tests/test_ui.cpp | Automatizada |
| CP-11 | Entradas invalidas y banner de error | `cp11_entradasInvalidas` | tests/test_ui.cpp | Automatizada |
| CP-12 | Registro de lectura valido | `cp12_registrarLectura` | tests/test_ui.cpp | Automatizada |
| CP-13 | Benchmark pequeno (1 680 lecturas) | `cp13_benchmarkPequeno` | tests/test_model.cpp | Automatizada |
| CP-14 | Usabilidad: 5 tareas | `cp14_cincoTareasDesdeLaInterfaz` | tests/test_ui.cpp | Automatizada (flujo) + manual (5 companeros) |
| CP-15 | 50 x 30: mediana < 100 ms, memoria < 1 MB | `cp15_benchmarkCompleto` | tests/test_model.cpp | Automatizada + medicion manual en el equipo propio |

Ejecucion: `ctest --test-dir build --output-on-failure`