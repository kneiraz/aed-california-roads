# Análisis de la red de carreteras de California (`roadNet-CA`) en C++

Proyecto de **Algoritmos y Estructuras de Datos I (Tema 4: Grafos)** centrado en el modelado, análisis estructural y estudio experimental de escalabilidad sobre la red vial de California del dataset **SNAP (`roadNet-CA`)**.

A diferencia del ejemplo de caminos mínimos en carreteras de Murcia (grafo dirigido y ponderado con tiempos de viaje), este proyecto modela la red de California como un **grafo simple, no dirigido y no ponderado** (~1.965.206 intersecciones y ~2.766.607 tramos), enfocándose en conectividad, componentes conexas, puntos de articulación y rendimiento al crecer el tamaño del grafo.

## Estructura del proyecto

- `src/main.cpp`: implementación en C++17 de la carga del grafo (listas de adyacencia sin duplicados ni bucles), BFS (distancia mínima en tramos y conectividad), componentes conexas (BFS) y puntos de articulación (algoritmo de Tarjan iterativo), con medición de tiempos mediante `std::chrono`.
- `data/`: fichero del dataset de carreteras de California (`roadNet-CA.txt`).
- `results/`: resultados de las pruebas de escalabilidad (`escalabilidad.txt`) y gráficas generadas para el análisis.
- `Makefile`: automatización de compilación y ejecución de pruebas.

## Requisitos

- Compilador **C++ con soporte C++17** (`g++`, por ejemplo vía MSYS2/MinGW-w64 en Windows, Linux o máquina virtual).
- Opcional: `make` para usar los atajos del `Makefile`, y **Python 3** (`matplotlib` / `pandas`) si se desean generar gráficas de resultados.
- Dataset `roadNet-CA.txt` de SNAP colocado en `data/roadNet-CA.txt`.

## Compilación y ejecución

### Opción 1: Usando `g++` directamente

```bash
g++ -std=c++17 -O2 src/main.cpp -o california
./california data/roadNet-CA.txt 10000
