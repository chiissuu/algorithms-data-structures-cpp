#include "ListaEnlazada.h"
#include <string.h>
#include <iostream>
#include "assertdomjudge.h"

// Tanto las explicaciones de las funciones como su complejidad temporal y espacial,
// precondiciones retorno y parametros viene en el fichero ListaEnlazada.h

// Constructor de la clase: crea una lista vacia
ListaEnlazada::ListaEnlazada() {
    lista = nullptr;
    n = 0;
}

// Metodo privado: devuelve el nodo en la posicion indicada
Nodo* ListaEnlazada::getNodo(int posicion) { // ListaEnlazada:: delante de getNodo no de Nodo*

    // Posiciion valida
    assertdomjudge(posicion >= 0 && posicion < n);

    // lista apunta al primer nodo
    // aux es el puntero que se usa para recorrer
    // En cada iteración salta al siguiente nodo siguiendo la dirección del nodo actual 
    Nodo* aux = lista;
    for (int i = 0; i < posicion; i++) {
        aux = aux->siguienteNodo;
    }
    return aux; // Devuelve un puntero al nodo de n posicion
}

// Destructor de la clase: libera todos los nodos de la lista
ListaEnlazada::~ListaEnlazada() {

    Nodo* aux = lista;

    while (aux != nullptr) { // Se recorre la lista nodo a nodo hasta llegar a nullptr, que indica el final. 
        Nodo* siguiente = aux->siguienteNodo;
        delete aux;
        aux = siguiente;
    }

    lista = nullptr;
    n = 0;
}

// Devuelve el valor del nodo en una posicion valida
int ListaEnlazada::getValor(int posicion) {

    assertdomjudge(posicion >= 0 && posicion < n);

    // Se llama a la funcion getNodo con una posicion valida que nos ujn puntero al nodo de esa posicion y sacamos el elemento de ese nodo.
    return getNodo(posicion)->elemento; 
}

// Modifica el valor del nodo en una posicion valida
void ListaEnlazada::setValor(int posicion, int nuevoValor) {

    assertdomjudge(posicion >= 0 && posicion < n);

    // Se llama a la funcion getNodo con una posicion valida que nos ujn puntero al nodo de esa posicion y modificamos el elemento de ese nodo.
    getNodo(posicion)->elemento = nuevoValor;
}

// Devuelve el numero actual de elementos (nodos)
int ListaEnlazada::getN() {
    return n;
}

// Inserta un nuevo nodo en la posicion indicada
void ListaEnlazada::insertar(int posicion, int nuevoValor) {

    // Se puede insertar un nodo en la primera posicion, 0, en el medio y al final, n.
    assertdomjudge(posicion >= 0 && posicion <= n);

    // Se crea un nuevo nodo
    Nodo* nuevo = new Nodo;
    nuevo->elemento = nuevoValor;
    nuevo->siguienteNodo = nullptr;

    // Caso base, se inserta el nodo al principio, donde lista es un puntero al pirmer nodo de la lista.
    // por ende, el nuevo nodo apuntara a este en el campo de siguienteNodo y sera ahora el primer nodo de la lisya
    if (posicion == 0) {
        nuevo->siguienteNodo = lista;
        lista = nuevo;
    } else { // Caso de insertar en el mdio o en el final, buscamos con el metodo prrivado cual es el nodo
       //anterior a posicion y modificamos los valores de punteros de siguienteNodo.
        Nodo* anterior = getNodo(posicion - 1);
        nuevo->siguienteNodo = anterior->siguienteNodo;
        anterior->siguienteNodo = nuevo;
    }

    // Incrementamos el numero de nodos
    n++;
}

// Elimina el nodo de la posicion indicada
void ListaEnlazada::eliminar(int posicion) {

    // Que exista la posicion. No incluimos a n en este caso porque en eliminar solo puedes borrar posiciones que ya existen
    assertdomjudge(posicion >= 0 && posicion < n);

    // Varibale auxiliar para guardar el nodo a eliminar.
    Nodo* borrar = nullptr;

    // Caso base, eliminamos el primer nodo, apuntamos a lista que es el puntero qie apunta al primer nodo de la lista y se sustutuyen los avlores.
    if (posicion == 0) {
        borrar = lista;
        lista = lista->siguienteNodo;
    } else { // Caso del medio o final de la lista, obtenemos con getnodo el nodo anterior al de la posicion que queremos
       // y sustituimos los valores del borrado con los del anterior para que siga con sentido.
        Nodo* anterior = getNodo(posicion - 1);
        borrar = anterior->siguienteNodo;
        anterior->siguienteNodo = borrar->siguienteNodo;
    }

    // Borramos el nodo y decrementamos en 1 n que son los nodos totales.
    delete borrar;
    n--;
}

// Concatena al final todos los elementos de otra lista
void ListaEnlazada::concatenar(ListaEnlazada *listaAConcatenar) {
    
    //La otra lista tiene que existir
    assertdomjudge(listaAConcatenar != nullptr);

    // El nodo auxiliar va a apuntar a al primer nodo de la lista a concatenar
    Nodo* aux = listaAConcatenar->lista;

    // Mientras haya nodos en la lista,
    while (aux != nullptr) {
        insertar(n, aux->elemento); // Se inserta un nodo al final
        aux = aux->siguienteNodo; // Y se pasa al siguiente nodo para insertar ese en la siguiente iteracion
    }
    // En resumen, en cada iteración se inserta un nuevo nodo en la última posición de la lista actual, con el valor del nodo de la lista pasada por parámetro
}

// Busca un elemento y devuelve su posicion o -1 si no esta
int ListaEnlazada::buscar(int elementoABuscar) {
    
    // Puntero a la primera posición, y variable posicion para devolver en que posocion esta el elemntoa hallado.
    Nodo* aux = lista;
    int posicion = 0;

    // Mientras que el puntero no sea nullptr, que es el nood final, busca valor a valor el elemneto pasadp
    // por parametro. Si en una iteracion no lo halla pasa al siguiente nodo hasta llegar a nullptr donde no se 
    //habra hallado y se devolvera -1.
    while (aux != nullptr) {
        if (aux->elemento == elementoABuscar) {
            return posicion;
        }
        aux = aux->siguienteNodo;
        posicion++;
    }

    return -1;
}

