#include "Agenda.h"
#include "assertdomjudge.h"
#include <iostream>

using namespace std;

// Funcion que muestra toda la tabla hash por pantalla
void Agenda::imprimir() {

    // Recorre todas las posiciones de la tabla hash
    for (int i = 0; i < capacidad; i++) {

        // Imprime para cada posicion si esta vacia, si esta borrada,
        // el telefono almacenado y el nombre almacenado
        cout << "Posicion " << i
        << " | Vacia: " << vacias[i]
        << " | Borrada: " << borradas[i]
        << " | Telefono: " << telefonos[i]
        << " | Nombre: " << nombres[i] << endl;
    }
}

