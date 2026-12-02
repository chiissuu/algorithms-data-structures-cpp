#include "Agenda.h"
#include "assertdomjudge.h"
#include <iostream>

using namespace std;


// Las descripciones de cada función, precondiciones, retornos y complejidades temporales y espaciales
// de cada función estan en el fichero .h de este ejercicio de HashDispersionCerrada. En este fichero
// esta el codigo y solo se explican las lineas de codigo que creo necesarias.


// "Una tabla hash es una estructura de acceso directo que permite insertar, buscar y eliminar elementos
// a partir de una clave, calculando la posición donde deben almacenarse mediante una función hash."
// clave → función hash → posición de la tabla

// Dispersion Cerrada:
//En este ejercicio, a diferencia del anterior, si la posicion calculada ya esta ocupada, la colision
// si se trata. Para ello se busca otra posicion libre dentro de la misma tabla hash.
//En dispersión cerrada se registran las posiciones borradas porque una casilla eliminada 
// no debe tratarse como vacía normal. Si se hiciera, la búsqueda podría detenerse antes 
// de tiempo y no encontrar contactos que fueron desplazados por colisiones a posiciones posteriores.

// Constructor de la AgendaHashDispersionCerrada
Agenda::Agenda(int capacidad) {

    // La capacidad debe de ser mas de cero, debe de existir.
    assertdomjudge(capacidad > 0);

    // Asignaciones y creaciones de los objetos del ejercicio.
    this->capacidad = capacidad;
    n = 0;
    nombres = new string[capacidad];
    telefonos = new long[capacidad];
    vacias = new bool[capacidad];
    borradas = new bool[capacidad];

    // Se inicializan los arrays de booleanos:
    // vacias a true porque al principio todas las posiciones estan vacias
    // borradas a false porque todavia no se ha borrado ningun contacto
    for (int i = 0; i < capacidad; i++) {
        vacias[i] = true;
        borradas[i] = false;
        telefonos[i] = 0;
        nombres[i] = "";
    }
}

// Destructor de AgendaHashDispersionCerrada.
Agenda::~Agenda() {

    // Borra los objetos creados por el constructor:
    delete[] nombres;
    delete[] telefonos;
    delete[] vacias;
    delete[] borradas;
}

// En esta función se pasa por parámetro el número de teléfono, se calcula el resto de dividirlo entre la
// capacidad de la tabla hash, y ese resto indica la posicion inicial que corresponde a ese teléfono dentro
// de la tabla hash.
// teléfono → telefono % capacidad → casilla inicial del array
int Agenda::obtenerPosicion(long telefono) {
    return telefono % capacidad;
}

// Funcion que busca la posicion real de un telefono dentro de la agenda.
// En este ejercicio puede no estar en su posicion hash inicial, porque si hubo colision
// el contacto pudo guardarse en otra casilla posterior.
int Agenda::buscarContacto(long telefono) {

    // Se obtiene la posicion hash inicial del telefono
    int posInicial = obtenerPosicion(telefono);

    // pos va recorriendo la tabla hash y empieza en la posicion inicial
    int pos = posInicial;

    // Variable que cuenta cuantas posiciones se han recorrido para no dar mas de una vuelta completa
    int i = 0;

    // Se sigue buscando mientras no se haya recorrido toda la tabla y mientras la casillla actual
    // no sea una casilla vacia que nunca haya sido usada.
    while (i < capacidad && (!vacias[pos] || borradas[pos])) {

        // Si la posicion no esta vacia y el telefono guardado coincide con el buscado,
        // esa es la posicion real del contacto y se devuelve.
        if (!vacias[pos] && telefonos[pos] == telefono) {
            return pos;
        }

        // Si no esta ahi, se pasa a la siguiente posicion de la tabla hash.
        // El % capacidad permite volver al principio si se llega al final del array.
        pos = (pos + 1) % capacidad;
        i++;
    }

    // Si no se ha encontrado, se devuelve -1
    return -1;
}

// Funcion que busca una posicion libre donde introducir un nuevo contacto.
// Si la posicion hash inicial esta ocupada, se sigue buscando.
int Agenda::buscarHueco(long telefono) {

    // Se comprueba que la tabla hash no este llena
    assertdomjudge(!isLlena());

    // Se obtiene la posicion hash inicial
    int pos = obtenerPosicion(telefono);

    // Variable para controlar que no se recorra mas de una vuelta completa
    int i = 0;

    // Mientras la posicion no este vacia y tampoco este borrada, significa que esta ocupada
    // por un contacto valido, asi que hay que seguir buscando.
    while (i < capacidad && !vacias[pos] && !borradas[pos]) {
        pos = (pos + 1) % capacidad;
        i++;
    }

    // Se devuelve la posicion donde se puede insertar el nuevo contacto
    return pos;
}

// Funcion que comprueba si la tabla hash esta llena
bool Agenda::isLlena() {

    // Si el numero de elementos actuales es igual a la capacidad, la tabla esta llena
    return n == capacidad;
}

// Función que comprueba si un telefono esta guardado en la agenda.
bool Agenda::existeContacto(long telefono) {

    // Si buscarContacto devuelve una posicion distinta de -1, el contacto existe
    return buscarContacto(telefono) != -1;
}

// Metodo que devuelve el nombre del contacto asociado a un telefono
string Agenda::getContacto(long telefono) {

    // Se comprueba si existe el contacto, si esta guardado en la tabla hash
    assertdomjudge(existeContacto(telefono));

    // Se obtiene la posicion real del contacto en la tabla hash
    int pos = buscarContacto(telefono);

    // Y se retorna el nombre almacenado en esa posicion
    return nombres[pos];
}

// Funcion que sirve para insertar un nuevo contacto en la agenda
void Agenda::introducirContacto(long telefono, string contacto) {

    // Se verifica que la tabla hash no este llena y que el contacto no exista ya
    assertdomjudge(!isLlena() && !existeContacto(telefono));

    // Se busca una posicion libre valida para insertar el contacto
    int pos = buscarHueco(telefono);

    // Guarda el telefono en esa posicion
    telefonos[pos] = telefono;

    // Guarda el nombre en esa posicion
    nombres[pos] = contacto;

    // La posicion deja de estar vacia porque ya contiene un contacto
    vacias[pos] = false;

    // Y deja de estar borrada, porque ahora vuelve a haber un contacto valido en ella
    borradas[pos] = false;

    // Aumenta el numero de elementos guardados en la tabla hash
    n++;
}

// Metodo que sirve para eliminar un contacto de la agenda
void Agenda::eliminarContacto(long telefono) {

    // Se verifica si existe el contacto
    assertdomjudge(existeContacto(telefono));

    // Se obtiene la posicion real del contacto en la tabla hash
    int pos = buscarContacto(telefono);

    // La posicion pasa a considerarse vacia
    vacias[pos] = true;

    // Y tambien queda marcada como borrada
    borradas[pos] = true;

    // Se reduce el numero de elementos actuales de la tabla
    n--;
}

