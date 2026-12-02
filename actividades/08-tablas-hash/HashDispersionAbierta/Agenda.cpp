#include "Agenda.h"
#include "assertdomjudge.h"
#include <iostream>

using namespace std;


// Las descripciones de cada función, precondiciones, retornos y complejidades temporales y espaciales
// de cada función estan en el fichero .h de este ejercicio de HashDispersionAbierta. En este fichero
// esta el codigo y solo se explican las lineas de codigo que creo necesarias.


// "Una tabla hash es una estructura de acceso directo que permite insertar, buscar y eliminar elementos
// a partir de una clave, calculando la posición donde deben almacenarse mediante una función hash."
// clave → función hash → posición de la tabla

// Dispersion Abierta:
// En este ejercicio, a diferencia del anterior de dispersion cerrada, si dos telefonos dan la misma
// posicion hash, no se busca otra casilla del array principal.
// La colision se trata guardando todos los contactos de esa misma posicion dentro de una lista enlazada.
// Es decir, cada posicion de la tabla hash contiene una lista enlazada de contactos.


// Constructor de la AgendaHashDispersionAbierta
Agenda::Agenda(int capacidad) {

    // La capacidad debe de ser mayor que cero.
    assertdomjudge(capacidad > 0);

    // Asignaciones y creaciones de los objetos del ejercicio.
    this->capacidad = capacidad;
    n = 0; // numero actual de numeros guadados en la agenda.
    tabla = new ListaEnlazada[capacidad];
}

// Destructor de AgendaHashDispersionAbierta.
Agenda::~Agenda() {

    // Borra el vector de listas enlazadas creado por el constructor.
    delete[] tabla;
}

// En esta función se pasa por parámetro el número de teléfono, se calcula el resto de dividirlo entre la
// capacidad de la tabla hash, y ese resto indica la posicion de la tabla hash en la que esta la lista
// enlazada donde debe ir ese telefono.
// teléfono → telefono % capacidad → posicion del vector de listas
int Agenda::obtenerPosicion(long telefono) {
    return telefono % capacidad;
}

// Función que comprueba si un telefono esta guardado en la agenda.
bool Agenda::existeContacto(long telefono) {

    // Se calcula la posicion hash del telefono.
    int pos = obtenerPosicion(telefono);

    // Se recorre la lista enlazada de esa posicion buscando el telefono.
    for (int i = 0; i < tabla[pos].getN(); i++) {
        Contacto c = tabla[pos].getValor(i);
        if (c.telefono == telefono) {
            return true;
        }
    }

    return false;
}

// Metodo que devuelve el nombre del contacto asociado a un telefono
string Agenda::getContacto(long telefono) {

    // Se comprueba si existe el contacto, si esta guardado en la tabla hash
    assertdomjudge(existeContacto(telefono));

    // Se obtiene la posicion de la tabla hash
    int pos = obtenerPosicion(telefono);

    // Se recorre la lista enlazada de esa posicion hasta encontrar el telefono
    for (int i = 0; i < tabla[pos].getN(); i++) {
        Contacto c = tabla[pos].getValor(i);
        if (c.telefono == telefono) {
            return c.nombre;
        }
    }

    return ""; // cadena vacia si no se encuentra en conacto por que string Agenda
}

// Funcion que sirve para insertar un nuevo contacto en la agenda
void Agenda::introducirContacto(long telefono, string contacto) {

    // Se verifica que el contacto no exista ya
    assertdomjudge(!existeContacto(telefono));

    // Se obtiene la posicion de la tabla hash
    int pos = obtenerPosicion(telefono);

    // Se crea el nuevo contacto a insertar
    Contacto nuevoContacto;
    nuevoContacto.telefono = telefono;
    nuevoContacto.nombre = contacto;

    // Se inserta al final de la lista enlazada de esa posicion
    //tabla[pos].insertar(tabla[pos].getN(), nuevoContacto);
    tabla[pos].insertar(0, nuevoContacto);
    // Aumenta el numero total de elementos guardados en la agenda
    n++;
}

// Metodo que sirve para eliminar un contacto de la agenda
void Agenda::eliminarContacto(long telefono) {

    // Se verifica si existe el contacto
    assertdomjudge(existeContacto(telefono));

    // Se obtiene la posicion de la tabla hash
    int pos = obtenerPosicion(telefono);

    // Se recorre la lista enlazada hasta encontrar el contacto
    for (int i = 0; i < tabla[pos].getN(); i++) {
        Contacto c = tabla[pos].getValor(i);
        if (c.telefono == telefono) {
            tabla[pos].eliminar(i); // Se elimina el nodo de la lista enlazada que contiene le conacto a borrar.
            n--;  // Decrementa el numero total de elementos guardados en la agenda
            return;
        }
    }
}

