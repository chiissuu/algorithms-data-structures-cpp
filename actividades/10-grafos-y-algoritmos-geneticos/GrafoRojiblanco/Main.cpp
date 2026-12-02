#include <iostream>
#include "Grafo.h"

using namespace std;

/*
 * Descripcion general del programa:
 * El programa lee varios casos de prueba. Cada caso representa un grafo no
 * dirigido. Para cada grafo se comprueba si es rojiblanco, es decir, si sus
 * vertices pueden colorearse usando dos colores sin que haya una arista entre
 * dos vertices del mismo color. El programa termina cuando el numero de
 * vertices leido es 0.
 */

/*
 * 1. Funcion principal main()
 * Descripcion: Lee los casos de prueba, construye cada grafo, inserta sus
 * aristas y muestra SI si el grafo es rojiblanco o NO en caso contrario.
 * Retorno: devuelve 0 si el programa finaliza correctamente.
 * Precondicion: la entrada debe seguir el formato indicado en el enunciado.
 * Complejidad temporal: O(C * V^2), siendo C el numero de casos de prueba
 * y V el numero de vertices de cada grafo.
 * Complejidad espacial: O(V^2), por la matriz de adyacencia del grafo.
 */
int main() {

    int V; // guardamos el numero de vertices del grafo.

    cin >> V; // lectura de ellos por consola

    // Cuando v vale 0 el porgrama se acaba
    while (V != 0) {

        //Numero de aristas del grafo
        int A;

        //Lectura del numero de aristas
        cin >> A;

        //Creamos un objeto de la clase grafo con v vertices.
        Grafo grafo(V);

        // Bucle for para leer las a aristas del grafo.
        for (int i = 0; i < A; i++) {

            // se guarda los dos extremos de cada arista
            int origen, destino;

            // 0 1 significa que hay una arista entre 0 y 1.
            cin >> origen >> destino;

            //Insertar la arista en el grafo
            grafo.insertarArista(origen, destino);
        }

        // Se comprueba si este grafo introducido se puede pintar de rojiblanco
        if (grafo.esRojiblanco()) {

            // Si se peude colorear perfcetammete con dos colores: SI
            cout << "SI" << endl;
        }
        else {

            // SI no se puede colorear perfectamente con dos colores: NO
            cout << "NO" << endl;
        }

        // Se siguen leyendo el numero de vertices del siguiente grafo que se intruzca.
        cin >> V;
    }

    return 0;
}

