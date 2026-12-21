# Análisis de la red de carreteras de California (`roadNet-CA`) en C++

Proyecto de **Algoritmos y Estructuras de Datos I (Tema 4: Grafos)** sobre la red vial de California del dataset **SNAP (`roadNet-CA`)** (~1.965.206 intersecciones y ~2.766.607 tramos).

A diferencia del proyecto de ejemplo de Murcia (un grafo dirigido y ponderado con tiempos de viaje donde se busca una ruta con Dijkstra y se dibuja en un mapa)[cite: 2], aquí la red se modela como un **grafo simple, no dirigido y no ponderado** (sin coordenadas geográficas ni pesos en las aristas). El programa analiza conectividad, componentes conexas, intersecciones críticas y escalabilidad en C++.

## Requisitos

- Compilador **C++ con soporte C++17** (`g++`, por ejemplo en MSYS2/MinGW-w64 en Windows, Linux o máquina virtual).
- Opcional: `make` para utilizar los atajos del `Makefile`.
- Opcional: **Python 3** (por ejemplo, `matplotlib` / `pandas`) si se desea generar gráficas a partir de los datos de `results/`.
- Dataset `roadNet-CA.txt` de SNAP disponible en `data/roadNet-CA.txt`.

## Compilación

Desde la carpeta del proyecto, puedes compilar con `make`:

```bash
make
```

O directamente con `g++`:

```bash
g++ -std=c++17 -O2 -Wall -Wextra src/main.cpp -o california
```

Para limpiar los binarios generados:

```bash
make clean
```

## Ejecución y problemas resueltos

El programa admite límite de nodos (`max_nodos`), nodos de origen y destino opcionales, y exportación opcional a CSV (`--csv`, utilidad añadida fuera del núcleo algorítmico para facilitar el análisis y la generación de gráficas).

### Ejemplo de ejecución sobre un subgrafo

```bash
./california data/roadNet-CA.txt 10000 0 9999
```
> **Nota en Windows (PowerShell):** Si al ejecutar `./california ...` aparece `CommandNotFoundException`, asegúrate primero de haber compilado el proyecto con `make` y ejecuta el binario correspondiente (por ejemplo, `.\california.exe data/roadNet-CA.txt 10000 0 9999`).

Muestra el número de vértices cargados, aristas simples, tiempo de carga y los resultados de los problemas planteados:

- **Problema 1 — Conectividad y menor número de tramos (BFS):** comprueba si existe camino entre dos intersecciones y devuelve la distancia mínima en número de aristas (`-1` si no están conectadas en el subgrafo considerado).
- **Problema 2 — Regiones desconectadas (Componentes conexas con BFS):** calcula cuántas componentes conexas existen y el tamaño de la componente principal.
- **Problema 3 — Intersecciones críticas (Puntos de articulación con Tarjan):** identifica vértices cuya eliminación desconectaría parte del grafo, utilizando un recorrido DFS iterativo para evitar desbordamiento de pila en grafos grandes.
- **Problema 4 — Escalabilidad:** permite ejecutar el análisis sobre tamaños crecientes (`1.000`, `10.000`, `100.000` y `1.000.000` vértices) y medir tiempos con `std::chrono`.

Puedes consultar la ayuda con:

```bash
./california --ayuda
```

## Resultados y experimentación (`results/`)

Los registros de ejecución se almacenan en `results/` (por ejemplo, `results/escalabilidad.txt` y, si se genera con `--csv`, un fichero `.csv` con las métricas).

### Resumen de resultados en subgrafos crecientes

| Vértices | Aristas simples | Carga (ms) | BFS dist. (ms) | Comp. conexas (ms) | Mayor comp. | Puntos articulación (ms) | Cant. art. |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **1.000** | 1.328 | 558,019 | 24 (0,014) | 18 (0,026) | 550 | 0,061 | 226 |
| **10.000** | 14.802 | 552,004 | -1 (0,110) | 62 (0,258) | 4.212 | 0,501 | 1.336 |
| **100.000** | 139.151 | 563,941 | -1 (1,013) | 41 (2,077) | 43.928 | 11,077 | 17.984 |
| **1.000.000** | 1.415.400 | 765,814 | -1 (7,535) | 1.142 (37,038) | 673.178 | 109,639 | 159.601 |

### Lectura de los resultados por problema

- **Conectividad (BFS):** En el corte de `1.000` vértices existe camino de `0` a `999` en `24` tramos; en los cortes de `10.000`, `100.000` y `1.000.000` el resultado `-1` indica que no hay camino entre el primer y el último nodo dentro de ese subgrafo parcial.
- **Componentes conexas:** Al tomar cortes parciales por orden de aparición, aparecen múltiples componentes aisladas, pero la componente principal crece progresivamente (`550` $\to$ `4.212` $\to$ `43.928` $\to$ `673.178` vértices) al incorporarse más tramos.
- **Puntos de articulación (Tarjan):** Se detectan numerosos nodos críticos (por ejemplo, `159.601` en el corte de `1.000.000` vértices), lo que refleja la estructura ramificada de una red de carreteras donde muchos cruces o enlaces actúan como puntos de paso.
- **Escalabilidad:** Los tiempos de BFS, componentes conexas y Tarjan crecen de forma aproximadamente lineal con el tamaño del grafo ($O(V + E)$), manteniéndose en milisegundos incluso en un millón de vértices.

## Estructura

- `src/main.cpp`: clase `GrafoNoDirigido`, carga del grafo, BFS (distancia y componentes conexas), Tarjan iterativo para puntos de articulación, medición de tiempos y exportación opcional a CSV.
- `data/`: fichero `roadNet-CA.txt` del dataset de SNAP.
- `results/`: resultados de las pruebas de escalabilidad (y ficheros CSV/gráficas si se generan).
- `Makefile`: compilación y limpieza del ejecutable.