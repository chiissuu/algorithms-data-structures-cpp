#include "ListaContigua.h"
#include <string.h>
#include <iostream>
#include "assertdomjudge.h"

using namespace std;

// Tanto las explicaciones de las funciones como su complejidad temporal y espacial,
// precondiciones retorno y parametros viene en el fichero ListaContigua.h

// Constructor de la clase
ListaContigua::ListaContigua(int incremento) {

    assertdomjudge(incremento > 0);

    this->incremento = incremento;
    this->n = 0;
    this->capacidad = incremento;
    this->vector = new int[capacidad];
}

// Destructor de la clase
ListaContigua::~ListaContigua() {
    delete[] vector;
}

// Se devuelve el valor en una posicion valida
int ListaContigua::getValor(int posicion) {
    
    // Para que la posicion sea valida, tiene que ser mayor o igual a 0 y menor al numero actual de elementos almacenados.
    assertdomjudge(posicion >= 0 && posicion < n);

    return vector[posicion];
}

// Modifica el valor en una posicion valida
void ListaContigua::setValor(int posicion, int nuevoValor) {

    // Para que la posicion sea valida, tiene que ser mayor o igual a 0 y menor al numero actual de elementos almacenados.
    assertdomjudge(posicion >= 0 && posicion < n);

    vector[posicion] = nuevoValor;
}

// Devuelve el numero de elementos almacenados
int ListaContigua::getN() {
    return n;
}

// Inserta nuevoValor en posicion, desplazando a la derecha
void ListaContigua::insertar(int posicion, int nuevoValor) {

    // Para que la posicion sea valida, tiene que ser mayor o igual a 0 y menor o igual al numero actual de elementos almacenados.
    assertdomjudge(posicion >= 0 && posicion <= n);

    // Si no hay espacio, aumenta capacidad
    if (n == capacidad) {
        int nuevaCapacidad = capacidad + incremento;
        int *nuevoVector = new int[nuevaCapacidad];

        for (int i = 0; i < n; i++) {
            nuevoVector[i] = vector[i];
        }

        delete[] vector;
        vector = nuevoVector;
        capacidad = nuevaCapacidad;
    }

    // Desplazar elementos una posicion a la derecha
    if (posicion < n) {
        // memmove(destino, origen, bytes);, mueve/copía datos dentro del mismo array
        memmove(&vector[posicion + 1], &vector[posicion], (n - posicion) * sizeof(int));
        // (n - posicion) = numero de elementos desde 'posicion' hasta el final que se mueven en bytes
        // Se copian los elementos desde 'posicion' hacia 'posicion+1', desplazándolos a la derecha
    }

    vector[posicion] = nuevoValor;
    n++;
}

