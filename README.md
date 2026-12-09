# Algoritmos y Estructuras de Datos en C++

[![CI](https://github.com/chiissuu/algorithms-data-structures-cpp/actions/workflows/ci.yml/badge.svg)](https://github.com/chiissuu/algorithms-data-structures-cpp/actions/workflows/ci.yml) [![Licencia: MIT](https://img.shields.io/badge/licencia-MIT-green)](LICENSE)

Actividades y problemas de la asignatura **Análisis y Diseño de Algoritmos** (2º del Grado en Ingeniería del Software, U-TAD, curso 2025-2026).

Cada ejercicio implementa desde cero la estructura de datos o la técnica algorítmica correspondiente, documenta en el código sus **precondiciones y su complejidad temporal y espacial**, e incluye **casos de prueba** (`.in` / `.ans`) en formato DOMjudge.

## Contenido

| # | Carpeta | Técnica / estructura | Ejercicios |
|---|---------|----------------------|------------|
| 01 | `actividades/01-matrices` | TAD y memoria dinámica | Clase `Matriz` (operaciones, copia, liberación de memoria) |
| 02 | `actividades/02-algoritmos-ordenacion` | Ordenación O(n²) | Burbuja, inserción, selección |
| 03 | `actividades/03-recursividad` | Recursividad | Combinaciones, palíndromo, raíz cuadrada, operaciones con matrices |
| 04 | `actividades/04-divide-y-venceras-programacion-dinamica` | Divide y vencerás, programación dinámica | Mergesort, combinaciones con el triángulo de Pascal |
| 05 | `actividades/05-backtracking-y-voraces` | Backtracking, algoritmo voraz | Salida de un laberinto, cambio de monedas |
| 06 | `actividades/06-listas-contigua-enlazada` | Listas | Lista contigua redimensionable y lista doblemente enlazada |
| 07 | `actividades/07-pilas-colas-listas-circulares` | Pilas, colas, listas circulares | Torres de Hanói, ruleta rusa, simulación de supermercado |
| 08 | `actividades/08-tablas-hash` | Tablas hash | Agenda sin colisiones, con dispersión abierta y con dispersión cerrada |
| 09 | `actividades/09-arbol-binario-busqueda-cola-prioridad` | Árboles y montículos | Árbol binario de búsqueda, cola de prioridad (montículo) |
| 10 | `actividades/10-grafos-y-algoritmos-geneticos` | Grafos (BFS) y algoritmos genéticos | Grafo bicoloreable, raíces de un polinomio con un algoritmo genético |
| — | `concurso-programacion/dia-1` | Voraz, divide y vencerás, backtracking | Batería de coches, Eurocopa amañada, formas de sumar N |
| — | `concurso-programacion/dia-2` | Backtracking, lista circular | Numble, ¿quién empieza? |

## Compilar y ejecutar

Hace falta `g++` (Linux, WSL o MinGW en Windows).

En las carpetas con un único programa:

```bash
g++ -std=c++17 *.cpp -o programa
./programa < 1.in        # compara la salida con 1.ans
```

En las carpetas con varios programas (02, 03, 04, 05 y 06), compila cada `.cpp` que tenga `main` por separado. Por ejemplo:

```bash
g++ -std=c++17 mergesort.cpp -o mergesort && ./mergesort < 1.inMerge
g++ -std=c++17 mainEnlazada.cpp ListaEnlazada.cpp -o enlazada && ./enlazada < 1.inLEnlazada
```

Para compilar todo y comparar la salida de cada programa con sus casos `.ans` de una vez:

```bash
bash tests/run-tests.sh
```

GitHub Actions ejecuta este mismo script en cada push.

## Notas

- Las precondiciones usan `assertdomjudge`, la macro del corrector automático de la asignatura: imprime `ERROR` y termina el programa si no se cumple la condición.
- Algunas cabeceras marcadas como `NO MODIFICAR` (por ejemplo `Nodo.h`) forman parte de las plantillas proporcionadas por el profesorado. Las implementaciones son mías.

## Licencia

Distribuido bajo la licencia MIT. Consulta el archivo [LICENSE](LICENSE).

## Autor

**Jesús León Romero Atienza** · [GitHub](https://github.com/chiissuu)