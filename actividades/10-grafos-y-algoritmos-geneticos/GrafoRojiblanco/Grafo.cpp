#include "Grafo.h"

using namespace std;

// 1. Funcion colorearComponente(int verticeInicial, int colores[])
bool Grafo::colorearComponente(int verticeInicial, int colores[]) {

    // Comprobamos que el vertice inicial existe dentro del grafo.
    assert(verticeInicial >= 0 && verticeInicial < numVertices);

    // Creamos una cola para guardar los vertices que quedan pendientes de revisar.
    Cola cola;

    // Al vertice inicial le asignamos el color 0.
    // Podriamos considerar que 0 es rojo y 1 es blanco.
    colores[verticeInicial] = 0;

    // Metemos el vertice inicial en la cola para empezar el recorrido desde el.
    cola.encolar(verticeInicial);

    // Mientras haya vertices pendientes de revisar, seguimos recorriendo la componente.
    while (!cola.estaVacia()) {

        // Sacamos de la cola el siguiente vertice que vamos a revisar.
        int actual = cola.desencolar();

        // Recorremos todos los posibles vertices del grafo para ver cuales
        // estan conectados con el vertice actual.
        for (int vecino = 0; vecino < numVertices; vecino++) {

            // Si matriz[actual][vecino] vale 1, significa que existe una arista
            // entre el vertice actual y ese vecino.
            if (matriz[actual][vecino] == 1) {

                // Si el vecino todavia no tiene color, le asignamos el color
                // contrario al del vertice actual.
                if (colores[vecino] == -1) {

                    // Si actual tiene color 0, vecino tendra color 1.
                    // Si actual tiene color 1, vecino tendra color 0.
                    colores[vecino] = 1 - colores[actual];

                    // Metemos el vecino en la cola para revisar luego sus vecinos.
                    cola.encolar(vecino);
                }

                // Si el vecino ya tenia color y es igual al color del actual,
                // entonces hay una arista que une dos vertices del mismo color.
                // Por tanto, el grafo no puede ser rojiblanco.
                else if (colores[vecino] == colores[actual]) {
                    return false;
                }
            }
        }
    }

    // Si terminamos el recorrido sin encontrar conflictos de color,
    // esta componente si puede pintarse de rojiblanco.
    return true;
}

// 2. Funcion Grafo(int numVertices)
Grafo::Grafo(int numVertices) {

    // Numero de vertices valido: Debe ser mayor que 0 y no puede superar el maximo permitido.
    assert(numVertices > 0 && numVertices <= MAX_VERTICES);

    // Guardamos en el atributo de la clase el numero de vertices recibido.
    this->numVertices = numVertices;

    // Inicializamos toda la matriz de adyacencia a 0.
    // Un 0 significa que no existe arista entre dos vertices.
    for (int i = 0; i < MAX_VERTICES; i++) {
        for (int j = 0; j < MAX_VERTICES; j++) {

            // Al principio el grafo no tiene ninguna arista,
            // por eso todas las posiciones empiezan valiendo 0.
            matriz[i][j] = 0;
        }
    }
}

// 3. Funcion insertarArista(int origen, int destino)
void Grafo::insertarArista(int origen, int destino) {

    // Precondicion: origen y destino deben estar entre 0 y numVertices - 1.
    assert(origen >= 0 && origen < numVertices);
    assert(destino >= 0 && destino < numVertices);
    assert(origen != destino);

     // Marcamos que existe una arista desde origen hasta destino.
    matriz[origen][destino] = 1;
    // Como el grafo es no dirigido, tambien marcamos la arista contraria.
    matriz[destino][origen] = 1;
}

// 4. Funcion esRojiblanco()
bool Grafo::esRojiblanco() {

    // Array para guardar el color de cada vertice.
    int colores[MAX_VERTICES];

    // Inicializamos todos los vertices con -1.
    // El valor -1 significa que el vertice todavia no tiene color.
    for (int i = 0; i < numVertices; i++) {
        colores[i] = -1;
    }

    // Recorremos todos los vertices del grafo.
    // Esto es necesario porque el grafo puede no ser conexo.
    // Es decir, puede haber varias partes separadas entre si.
    for (int i = 0; i < numVertices; i++) {

        // Si el vertice i todavia no tiene color, significa que pertenece
        // a una componente que todavia no hemos recorrido.
        if (colores[i] == -1) {

            // Intentamos colorear toda la componente que empieza en i.
            // Si colorearComponente devuelve false, significa que ha encontrado
            // dos vertices conectados con el mismo color.
            if (!colorearComponente(i, colores)) {

                // En ese caso, el grafo no puede ser rojiblanco.
                return false;
            }
        }
    }

    // Si hemos podido colorear todas las componentes sin conflictos,  entonces el grafo si es rojiblanco.
    return true;
}

