#include "ListaCircular.h"
#include "assertdomjudge.h"


// Esta vez hago en el fichero .cpp las explicaciones de cada funcion,
// sus complejidades, retorno y precondiciones.


/* 1. Funcion getNodo(int posicion)
 * Metodo privado: devuelve el nodo en la posicion indicada.
 * Retorno: puntero al nodo situado en la posicion indicada.
 * Precondicion: assertdomjudge(0 <= posicion && posicion < n);
 * Complejidad temporal: O(n)
 * Complejidad espacial: O(1)
 */
Nodo* ListaCircular::getNodo(int posicion) { // ListaCircular:: delante de getNodo no de Nodo*

    // Posición valida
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



/* 2. Funcion ListaCircular()
 * Constructor por defecto.
 * Retorno: no devuelve ningun valor.
 * Precondicion: ninguna.
 * Complejidad temporal: O(1)
 * Complejidad espacial: O(1)
 */
ListaCircular::ListaCircular(){
	lista = NULL;
	n = 0;
}



/* 3. Funcion getValor(int posicion)
 * Devuelve el valor almacenado en la posicion indicada.
 * Retorno: string almacenado en el nodo de la posicion indicada.
 * Precondicion: assertdomjudge(0 <= posicion && posicion < n);
 * Complejidad temporal: O(n)
 * Complejidad espacial: O(1)
 */
string ListaCircular::getValor(int posicion){

	assertdomjudge(posicion >= 0 && posicion < n);

	// Se llama a la funcion getNodo con una posicion valida que nos ujn puntero al nodo de esa posicion y sacamos el elemento de ese nodo.
	return getNodo(posicion)->elemento;
}



/* 4. Funcion setValor(int posicion, string nuevoValor)
 * Sustituye el valor de la posicion indicada por nuevoValor.
 * Retorno: no devuelve ningun valor.
 * Precondicion: assertdomjudge(0 <= posicion && posicion < n);
 * Complejidad temporal: O(n)
 * Complejidad espacial: O(1)
 */
void ListaCircular::setValor(int posicion, string nuevoValor){

	assertdomjudge(posicion >= 0 && posicion < n);

	// Se llama a la funcion getNodo con una posicion valida que nos ujn puntero al nodo de esa posicion y modificamos el elemento de ese nodo.
	getNodo(posicion)->elemento = nuevoValor;
}



/* 5. Funcion getN()
 * Devuelve el numero de elementos de la lista. (nodos)
 * Retorno: numero de elementos de la lista.
 * Precondicion: ninguna.
 * Complejidad temporal: O(1)
 * Complejidad espacial: O(1)
 */
int ListaCircular::getN(){
	return n;
}



/* 6. Funcion insertar(int posicion, string nuevoValor)
 * Inserta un nuevo nodo con el valor nuevoValor en la posicion indicada.
 * Retorno: no devuelve ningun valor.
 * Precondicion: assertdomjudge(0 <= posicion && posicion <= n);
 * Complejidad temporal: O(n)
 * Complejidad espacial: O(1)
 */
void ListaCircular::insertar(int posicion, string nuevoValor) {

    // Se puede insertar un nodo en la primera posicion, 0, en el medio y al final, n.
    assertdomjudge(posicion >= 0 && posicion <= n);

    // Se crea un nuevo nodo y se guarda en él el valor recibido.
    Nodo* nuevo = new Nodo;
    nuevo->elemento = nuevoValor;

    // Caso base: la lista esta vacia.
    // Como la lista es circular y doblemente enlazada, el unico nodo que existe
    // debe apuntarse a si mismo tanto en siguienteNodo como en anteriorNodo.
    // Ademas, lista pasara a apuntar a este nuevo nodo, que sera el primero de la lista.
    if (n == 0) {
        nuevo->siguienteNodo = nuevo;
        nuevo->anteriorNodo = nuevo;
        lista = nuevo;
        n++;
        return;
    }

    // Si la posicion es n, significa que queremos insertar al final.
    // En una lista circular, insertar al final equivale a insertar justo antes del primer nodo,
    // es decir, antes de lista.
    // Por eso hacemos que actual sea lista.
    // En cualquier otro caso, buscamos el nodo que actualmente ocupa la posicion indicada,
    // ya que el nuevo nodo se insertara justo antes de él.
    Nodo* actual;
    if (posicion == n) {
        actual = lista;
    } else {
        actual = getNodo(posicion);
    }

    // Guardamos tambien el nodo anterior al nodo actual.
    // Como la lista es doblemente enlazada, cada nodo conoce tanto su siguiente como su anterior.
    Nodo* anterior = actual->anteriorNodo;

    // Ahora enlazamos el nuevo nodo entre anterior y actual.
    // El nuevo nodo debe apuntar hacia delante a actual y hacia atras a anterior.
    nuevo->siguienteNodo = actual;
    nuevo->anteriorNodo = anterior;

    // Despues, modificamos los nodos vecinos para que apunten al nuevo nodo.
    // El nodo anterior ahora tendra como siguiente al nuevo nodo,
    // y el nodo actual tendra como anterior al nuevo nodo.
    anterior->siguienteNodo = nuevo;
    actual->anteriorNodo = nuevo;

    // Si insertamos en la posicion 0, el nuevo nodo pasa a ser el primero de la lista,
    // por lo que el puntero lista debe actualizarse para apuntar a él.
    if (posicion == 0) {
        lista = nuevo;
    }

    // Incrementamos el numero de nodos de la lista.
    n++;
}



/* 7. Funcion eliminar(int posicion)
 * Elimina el nodo que ocupa la posicion indicada.
 * Retorno: no devuelve ningun valor.
 * Precondicion: assertdomjudge(0 <= posicion && posicion < n);
 * Complejidad temporal: O(n)
 * Complejidad espacial: O(1)
 */
void ListaCircular::eliminar(int posicion) {

    // Que exista la posicion. No incluimos a n en este caso porque en eliminar
    // solo puedes borrar posiciones que ya existen en la lista.
    assertdomjudge(posicion >= 0 && posicion < n);

    // Variable auxiliar que guarda el nodo que queremos eliminar.
    Nodo* borrar = getNodo(posicion);

    // Caso base: la lista solo tiene un unico nodo.
    // Al borrarlo, la lista se queda vacia, por lo que el puntero lista pasa a valer NULL
    // y el numero de nodos pasa a ser 0.
    if (n == 1) {
        delete borrar;
        lista = NULL;
        n = 0;
        return;
    }

    // En una lista circular doblemente enlazada, cada nodo conoce tanto el nodo anterior
    // como el siguiente, asi que guardamos ambos para poder reconectar la lista
    // saltandonos el nodo que vamos a borrar.
    Nodo* anterior = borrar->anteriorNodo;
    Nodo* siguiente = borrar->siguienteNodo;

    // Hacemos que el nodo anterior apunte al siguiente
    // y que el nodo siguiente apunte al anterior.
    // De esta forma, el nodo borrar queda desconectado de la lista.
    anterior->siguienteNodo = siguiente;
    siguiente->anteriorNodo = anterior;

    // Si eliminamos el primer nodo, el puntero lista debe actualizarse
    // para que apunte al que ahora pasa a ser el primer nodo, que es el siguiente.
    if (posicion == 0) {
        lista = siguiente;
    }

    // Borramos el nodo de memoria y decrementamos en 1 el numero total de nodos.
    delete borrar;
    n--;
}



/* 8. Funcion girar(int p)
 * Gira la lista circular.
 * Si p > 0, los elementos se desplazan a la derecha.
 * Si p < 0, los elementos se desplazan a la izquierda.
 * Retorno: no devuelve ningun valor.
 * Precondicion: ninguna.
 * Complejidad temporal: O(|p| mod n)
 * Complejidad espacial: O(1)
 */
/* 8. Funcion girar(int p)
 * Gira la lista circular.
 * Si p > 0, los elementos se desplazan a la derecha.
 * Si p < 0, los elementos se desplazan a la izquierda.
 * Retorno: no devuelve ningun valor.
 * Precondicion: ninguna.
 * Complejidad temporal: O(|p| mod n)
 * Complejidad espacial: O(1)
 */
void ListaCircular::girar(int p) {

    // Si la lista esta vacia, tiene un solo nodo o el giro es 0,
    // no hace falta hacer ningun cambio porque la lista quedaria igual.
    if (n == 0 || n == 1 || p == 0) {
        return;
    }

    // Calculamos cuantas posiciones reales hay que girar.
    // Como la lista es circular, dar n vueltas completas la deja igual,
    // por eso hacemos el resto de dividir p entre n.
    int vueltas = p % n;

    // Si vueltas es positivo, giramos a la derecha.
    // Al desplazarse los elementos a la derecha, el nuevo elemento en la posicion 0
    // pasa a ser el que antes estaba en la posicion 1, asi que avanzamos lista
    // al nodo siguiente.
    if (vueltas > 0) {
        for (int i = 0; i < vueltas; i++) {
            lista = lista->siguienteNodo;
        }
    }
    else if (vueltas < 0) { // Si vueltas es negativo, giramos a la izquierda.
        // Al desplazarse los elementos a la izquierda, el nuevo elemento en la posicion 0
        // pasa a ser el que antes estaba al final, asi que movemos lista al nodo anterior.
        for (int i = 0; i < -vueltas; i++) {
            lista = lista->anteriorNodo;
        }
    }
}


/* 9. Funcion ~ListaCircular()
 * Destructor.
 * Libera toda la memoria reservada por la lista.
 * Retorno: no devuelve ningun valor.
 * Precondicion: ninguna.
 * Complejidad temporal: O(n)
 * Complejidad espacial: O(1)
 */
ListaCircular::~ListaCircular(){
    // Mientras la lista tenga nodos, vamos eliminando siempre el primero.
    // Como eliminar(0) borra el nodo de la primera posicion y actualiza el puntero lista,
    // en cada iteracion la lista va quedando con un nodo menos.
    while (n > 0) {
        eliminar(0);
    }
}

