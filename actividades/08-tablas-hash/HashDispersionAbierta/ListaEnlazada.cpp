#include "ListaEnlazada.h"
#include "assertdomjudge.h"

using namespace std;

// Constructor de la lista enlazada
ListaEnlazada::ListaEnlazada() {
    lista = NULL;
    n = 0;
    posicionUltimoNodoAccedido = -1;
    punteroUltimoNodoAccedido = NULL;
}

// Funcion privada que devuelve el nodo de una posicion dada
Nodo * ListaEnlazada::getNodo(int posicion) {
    assertdomjudge(n > 0);
    assertdomjudge(posicion >= 0 && posicion <= n - 1);

    // Si el ultimo nodo accedido coincide con la posicion pedida, se reutiliza
    if (posicion == posicionUltimoNodoAccedido) {
        return punteroUltimoNodoAccedido;
    }

    Nodo *aux;

    // Si no hay cache util o la posicion pedida esta antes de la cache, se empieza desde el principio
    if (punteroUltimoNodoAccedido == NULL || posicion < posicionUltimoNodoAccedido) {
        aux = lista;
        for (int i = 0; i < posicion; i++) {
            aux = aux->siguienteNodo;
        }
    }
    else {
        // Si la cache sirve, se avanza desde el ultimo nodo accedido
        aux = punteroUltimoNodoAccedido;
        for (int i = posicionUltimoNodoAccedido; i < posicion; i++) {
            aux = aux->siguienteNodo;
        }
    }

    posicionUltimoNodoAccedido = posicion;
    punteroUltimoNodoAccedido = aux;

    return aux;
}

// Devuelve el elemento almacenado en una posicion
Contacto ListaEnlazada::getValor(int posicion) {
    return getNodo(posicion)->elemento;
}

// Modifica el elemento de una posicion
void ListaEnlazada::setValor(int posicion, Contacto nuevoValor) {
    getNodo(posicion)->elemento = nuevoValor;
}

// Devuelve el numero actual de elementos de la lista
int ListaEnlazada::getN() {
    return n;
}

// Inserta un nuevo elemento en una posicion dada
void ListaEnlazada::insertar(int posicion, Contacto nuevoValor) {
    assertdomjudge(posicion >= 0 && posicion <= n); // Se puede insertar desde la posicion 0 hasta la posicion n

    Nodo *nuevoNodo = new Nodo; // Se reserva memoria para el nuevo nodo
    nuevoNodo->elemento = nuevoValor; // Se guarda el contacto dentro del nodo
    nuevoNodo->anteriorNodo = NULL; // De momento no apunta a ningun nodo anterior
    nuevoNodo->siguienteNodo = NULL; // De momento no apunta a ningun nodo siguiente

    // Si la lista estaba vacia
    if (n == 0) {
        lista = nuevoNodo;  // El nuevo nodo pasa a ser el primero y unico de la lista
    } else if (posicion == 0) {   // Insertar al principio
        nuevoNodo->siguienteNodo = lista; // El nuevo nodo apunta al antiguo primero
        lista->anteriorNodo = nuevoNodo; // El antiguo primero ahora apunta hacia atras al nuevo nodo
        lista = nuevoNodo; // El puntero lista pasa a apuntar al nuevo primer nodo
    } else if (posicion == n){     // Insertar al final
        Nodo *ultimo = getNodo(n - 1); // Se obtiene el ultimo nodo actual de la lista
        ultimo->siguienteNodo = nuevoNodo; // El antiguo ultimo apunta ahora al nuevo nodo
        nuevoNodo->anteriorNodo = ultimo; // El nuevo nodo apunta hacia atras al antiguo ultimo
    } else {     // Insertar en una posicion intermedia

        Nodo *siguiente = getNodo(posicion); // Nodo que actualmente esta en la posicion donde queremos insertar
        Nodo *anterior = siguiente->anteriorNodo; // Nodo que va justo antes del nodo siguiente

        nuevoNodo->siguienteNodo = siguiente; // El nuevo nodo apunta hacia delante al nodo siguiente
        nuevoNodo->anteriorNodo = anterior; // El nuevo nodo apunta hacia atras al nodo anterior
        anterior->siguienteNodo = nuevoNodo; // El nodo anterior deja de apuntar a siguiente y apunta al nuevo
        siguiente->anteriorNodo = nuevoNodo; // El nodo siguiente deja de apuntar a anterior y apunta al nuevo
    }

    n++; // La lista tiene ahora un nodo/elemento mas

    // Necesario para limpiar la cache ya que sino da segmentation fault.
    posicionUltimoNodoAccedido = -1;
    punteroUltimoNodoAccedido = NULL;
}

// Elimina el elemento de una posicion dada
void ListaEnlazada::eliminar(int posicion) {

    assertdomjudge(n > 0);  // La lista no puede estar vacia
    assertdomjudge(posicion >= 0 && posicion <= n - 1); // La posicion debe existir dentro de la lista

    Nodo *borrar = getNodo(posicion);  // Se obtiene el nodo que se quiere eliminar

    // Si solo hay un elemento
    if (n == 1) {
        lista = NULL; // Al borrar el unico nodo, la lista queda vacia
    } else if (posicion == 0) {     // Eliminar el primero
        lista = borrar->siguienteNodo; // El segundo nodo pasa a ser el primero
        lista->anteriorNodo = NULL;  // El nuevo primero ya no tiene nodo anterior
    } else {     // Eliminar un nodo intermedio o el ultimo
        Nodo *anterior = borrar->anteriorNodo;  // Nodo que esta justo antes del que se va a borrar
        Nodo *siguiente = borrar->siguienteNodo;  // Nodo que esta justo despues del que se va a borrar

        anterior->siguienteNodo = siguiente; // El nodo anterior salta el nodo borrado y apunta al siguiente
        if (siguiente != NULL) {
            siguiente->anteriorNodo = anterior; // Si existe nodo siguiente, ahora apunta hacia atras al anterior
        }
    }

    delete borrar; // Se libera la memoria del nodo eliminado
    n--; // La lista tiene ahora un nodo/elemento menos

    // Necesario para limpiar la cache ya que sino da segmentation fault.
    posicionUltimoNodoAccedido = -1;
    punteroUltimoNodoAccedido = NULL;
}

// Concatena otra lista al final de la lista actual
void ListaEnlazada::concatenar(ListaEnlazada *listaAConcatenar) {
    assertdomjudge(listaAConcatenar != NULL);

    for (int i = 0; i < listaAConcatenar->getN(); i++) {
        insertar(n, listaAConcatenar->getValor(i));
    }
}

// Busca la posicion de un elemento en la lista
int ListaEnlazada::buscar(Contacto elementoABuscar) {
    for (int i = 0; i < n; i++) {
        Contacto actual = getValor(i);
        if (actual.telefono == elementoABuscar.telefono &&
            actual.nombre == elementoABuscar.nombre) {
            return i;
        }
    }
    return -1;
}

// Destructor de la lista enlazada
ListaEnlazada::~ListaEnlazada() {
    while (n > 0) {
        eliminar(0);
    }
}

