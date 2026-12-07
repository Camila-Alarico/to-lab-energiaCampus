# Datos CSV de ejemplo (Lab 11)

Formato: una fila por lectura horaria.

    edificio,umbral_kwh,hora,kwh

- `hora`: indice desde el inicio (0 = dia 1 00:00, 24 = dia 2 00:00).
- Decimales con punto. Lineas vacias y que empiezan con `#` se ignoran.
- Un edificio debe repetir siempre el mismo umbral; no se permiten horas duplicadas.
- Si hay un error se rechaza todo el archivo y se indica la linea.

| Archivo | Resultado esperado |
| --- | --- |
| campus_valido.csv | 3 edificios, 15 lecturas, 2 alertas |
| campus_invalido_encabezado.csv | Linea 1: encabezado invalido |
| campus_invalido_valor.csv | Linea 3: consumo invalido 'abc' |
| campus_invalido_umbral.csv | Linea 3: umbral distinto del declarado (40) |

Todos los datos son sinteticos.