#include "ListaContigua.h"
#include <string.h>
#include <iostream>
#include "assertdomjudge.h"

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
    
    // Para que la posicion sea valida, tiene que ser mayor a 0 y menor al numero actual de elementos almacenados.
    assertdomjudge(posicion >= 0 && posicion < n);

    return vector[posicion];
}

// Modifica el valor en una posicion valida
void ListaContigua::setValor(int posicion, int nuevoValor) {

    // Para que la posicion sea valida, tiene que ser mayor a 0 y menor al numero actual de elementos almacenados.
    assertdomjudge(posicion >= 0 && posicion < n);

    vector[posicion] = nuevoValor;
}

// Devuelve el numero de elementos almacenados
int ListaContigua::getN() {
    return n;
}

// Devuelve la capacidad maxima actual
int ListaContigua::getCapacidad() {
    return capacidad;
}

// Inserta nuevoValor en posicion, desplazando a la derecha
void ListaContigua::insertar(int posicion, int nuevoValor) {

    // Para que la posicion sea valida, tiene que ser mayor a 0 y menor al numero actual de elementos almacenados.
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

// Elimina el elemento en posicion, desplazando a la izquierda
void ListaContigua::eliminar(int posicion) {

    // Para que la posicion sea valida, tiene que ser mayor a 0 y menor al numero actual de elementos almacenados.
    assertdomjudge(posicion >= 0 && posicion < n);

    // Desplazar elementos una posicion a la izquierda
    if (posicion < n - 1) {
        // memmove(destino, origen, bytes);, mueve/copía datos dentro del mismo array
        memmove(&vector[posicion], &vector[posicion + 1], (n - posicion - 1) * sizeof(int));
        // (n - posicion - 1) = numero de elementos a mover desde la derecha de 'posicion' en bytes
        // Se copian los elementos desde 'posicion+1' hacia 'posicion', desplazándolos a la izquierda
    }

    n--;

    //la lista también debe reducir su capacidad cuando haya demasiado espacio libre, pero nunca por debajo de incremento
    if (capacidad > incremento && n <= capacidad - 2 * incremento) {
        int nuevaCapacidad = capacidad - incremento;
        if (nuevaCapacidad < incremento) {
            nuevaCapacidad = incremento;
        }

        int *nuevoVector = new int[nuevaCapacidad];
        for (int i = 0; i < n; i++) {
            nuevoVector[i] = vector[i];
        }

        delete[] vector;
        vector = nuevoVector;
        capacidad = nuevaCapacidad;
    }
}

// Concatena al final todos los elementos de otra lista
void ListaContigua::concatenar(ListaContigua *listaAConcatenar) {

    // La lista no puede ser NULL.
    assertdomjudge(listaAConcatenar != nullptr);

    for (int i = 0; i < listaAConcatenar->getN(); i++) {
        insertar(n, listaAConcatenar->getValor(i));
    }
}

// Busca un elemento y devuelve su posicion o -1 si no esta
int ListaContigua::buscar(int elementoABuscar) {
    for (int i = 0; i < n; i++) {
        if (vector[i] == elementoABuscar) {
            return i;
        }
    }
    return -1;
}

