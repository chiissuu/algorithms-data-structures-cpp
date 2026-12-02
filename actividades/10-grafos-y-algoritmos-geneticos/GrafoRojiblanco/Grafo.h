#pragma once

#include "Cola.h"
#include <cassert>

#define MAX_VERTICES 100

class Grafo {
private:

    int numVertices;
    int matriz[MAX_VERTICES][MAX_VERTICES];

    /* 1. Funcion colorearComponente(int verticeInicial, int colores[])
     * Descripcion: Intenta colorear una componente conexa del grafo usando dos
     * colores. Recorre los vertices pendientes mediante una cola normal.
     * Si encuentra dos vertices conectados con el mismo color, devuelve false.
     * Retorno: true si la componente se puede colorear correctamente,
     * false en caso contrario.
     * Precondicion: verticeInicial >= 0, verticeInicial < numVertices y
     * colores debe tener tamano suficiente para guardar numVertices posiciones.
     * Complejidad temporal: O(V^2), porque para cada vertice se revisan sus
     * posibles conexiones en la matriz de adyacencia.
     * Complejidad espacial: O(V), por la cola de vertices pendientes.
     */
    bool colorearComponente(int verticeInicial, int colores[]);

public:

    /* 2. Funcion Grafo(int numVertices)
     * Descripcion: Constructor de la clase Grafo. Inicializa el numero de
     * vertices y crea una matriz de adyacencia vacia, sin aristas.
     * Retorno: no devuelve ningun valor.
     * Precondicion: numVertices > 0 y numVertices <= MAX_VERTICES.
     * Complejidad temporal: O(V^2), porque inicializa la matriz de adyacencia.
     * Complejidad espacial: O(1), porque la matriz forma parte del objeto.
     */
    Grafo(int numVertices);

    /* 3. Funcion insertarArista(int origen, int destino)
     * Descripcion: Inserta una arista no dirigida entre los vertices origen
     * y destino. Al ser un grafo no dirigido, se marca la conexion en ambas
     * direcciones dentro de la matriz.
     * Retorno: no devuelve ningun valor.
     * Precondicion: origen y destino deben estar entre 0 y numVertices - 1.
     * Complejidad temporal: O(1).
     * Complejidad espacial: O(1).
     */
    void insertarArista(int origen, int destino);

    /* 4. Funcion esRojiblanco()
     * Descripcion: Comprueba si todo el grafo puede pintarse con dos colores.
     * Como el grafo puede no ser conexo, intenta colorear cada componente
     * independiente.
     * Retorno: true si el grafo es rojiblanco, false en caso contrario.
     * Precondicion: el grafo debe estar correctamente inicializado.
     * Complejidad temporal: O(V^2), porque se recorren todos los vertices y
     * sus posibles conexiones.
     * Complejidad espacial: O(V), por el array de colores y la cola usada
     * durante el recorrido.
     */
    bool esRojiblanco();
};

