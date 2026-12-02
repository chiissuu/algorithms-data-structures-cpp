#include "Agenda.h"
#include "assertdomjudge.h"
#include <iostream>

using namespace std;


// Las descripciones de cada función, precondiciones, retornos, y complejidades temporales y espaciales
// de cada función estan en el fichero .h de este ejercicio de HashSinColosion. En este fichero esta el
// codigo y solo se explican las lineas de de codigo que creo necesarias.


// "Una tabla hash es una estructura de acceso directo que permite insertar, buscar y eliminar elementos 4
// a partir de una clave, calculando la posición donde deben almacenarse mediante una función hash.""
// clave → función hash → posición de la tabla
// "ventaja principal es que permite acceder muy rápido a los datos, sin recorrer toda la estructura" 
// Tiene O(1) en sus funciones de busqueda, eliminacion y insercion.


// Constructor de la AgendaSinColision
Agenda::Agenda(int capacidad) {

    // La capacidad debe de ser mas de cero, debe de existir.
    assertdomjudge(capacidad > 0);

    // Asignaciones y creaciones de los objetos del ejercicio.
    this->capacidad = capacidad;
    nombres = new string[capacidad];
    telefonos = new long[capacidad];
    ocupados = new bool[capacidad];

    // Se incializa el array de booleanos de ocupados para cada casilla de la tabla hash que se define con la capcidad.
    for (int i = 0; i < capacidad; i++) {
        ocupados[i] = false;
    }
}

// Destructor de AgendaSinColision.
Agenda::~Agenda() {

    // Borra los objetos creados por el constructor:
    delete[] nombres;
    delete[] telefonos;
    delete[] ocupados;
}

// En esta función se pasa por parámetro el número de teléfono, se calcula el resto de dividirlo entre la
// capacidad de la tabla hash, y ese resto indica la posición que corresponde a ese teléfono dentro de la 
// tabla hash.
// teléfono → telefono % capacidad → casilla del array
int Agenda::obtenerPosicion(long telefono) {
    return telefono % capacidad;
}

// Función que comprueba si un telefono esta guardado en la agenda.
bool Agenda::existeContacto(long telefono) {

    //Se calcula la posicion Has del telefono
    int pos = obtenerPosicion(telefono);

    // Se devuelve true solo si la posicion esta ocupada y si el telefono guardado
    // en esa posicion es exactamente la que estamos buscando
    return ocupados[pos] && telefonos[pos] == telefono;
}

//  Metodo que devulve el nombre del contacto asociado a un telefono
string Agenda::getContacto(long telefono) {

    //Se comprueba si existe el contacto, si esta guardado en la tabla hash
    assertdomjudge(existeContacto(telefono));

    // Se obteine la posiciond e la tabla hash
    int pos = obtenerPosicion(telefono);

    // Y se retorna el nombre alamacenado en esa posicion
    return nombres[pos];
}

// Funcion que sirve para insertar un nuevo contacto en la agenda 
void Agenda::introducirContacto(long telefono, string contacto) {

    // Se obtiene la posicion de la tabla hash.
    int pos = obtenerPosicion(telefono);

    // Se verifica si la posicion esta libre, true es que la posicion ya esta ocupada: ERROR
    assertdomjudge(!ocupados[pos]);

    // Guarda el telefono en esa posicion
    telefonos[pos] = telefono;

    // Guarda el nombre en esa posocion
    nombres[pos] = contacto;

    // Se cambia el valor del array de booleanos de ocupados a true.
    ocupados[pos] = true;
}

// Metodo que sirve para eliminar un contacto de la agenda
void Agenda::eliminarContacto(long telefono) {

    // Se verifica si  existe el contacto existe 
    assertdomjudge(existeContacto(telefono));

    //Se calcula la posicion has del telefono 
    int pos = obtenerPosicion(telefono);

    //  Se cambia el valor del array de booleanos de ocupado a false.
    ocupados[pos] = false;
}

