#include "Cola.h"
#include "assertdomjudge.h"

/* 1. Funcion Cola()
 * Constructor de la cola. Inicializa los punteros principio y final a NULL.
 * Retorno: no devuelve ningun valor.
 * Precondicion: no tiene.
 * Complejidad temporal: O(1)
 * Complejidad espacial: O(1)
 */
Cola::Cola(){
  principio = NULL;
  final = NULL;
}

/* 2. Funcion encolar(int num)
 * Inserta un nuevo usuario al final de la cola.
 * Retorno: no devuelve ningun valor.
 * Precondicion: no tiene.
 * Complejidad temporal: O(1)
 * Complejidad espacial: O(1)
 */
void Cola::encolar(int num){

  // Creamos un nuevo nodo con el valor num. Como se inserta al final,
  // su siguiente sera NULL.
  Nodo *nuevo = new Nodo(num, NULL);

  // Si la cola esta vacia, el nuevo nodo pasa a ser tanto el primero
  // como el ultimo.
  if(estaVacia()){ // bool:true
    principio = nuevo;
    final = nuevo;
  } else { // bool:false
    // Si ya habia elementos, enlazamos el ultimo nodo actual con el nuevo
    // y actualizamos final para que apunte al nuevo ultimo nodo.
    final->siguiente = nuevo;
    final = nuevo;
  }
}

/* 3. Funcion desencolar()
 * Elimina el usuario situado al principio de la cola y devuelve su id.
 * Retorno: entero con el valor del usuario desencolado.
 * Precondicion: assertdomjudge(!estaVacia());
 * Complejidad temporal: O(1)
 * Complejidad espacial: O(1)
 */
int Cola::desencolar(){

  // precondicion, no se puede desencolar de una cola vacia.
  assertdomjudge(!estaVacia());

  // guardamos el valor del primer nodo, que es el que vamos a eliminar.
  int num = principio->valor;

  //npuntero auxiliar al primer nodo
  Nodo *aux = principio;

  // Avanzamos el puntero principio al siguiente nodo de la cola.
  principio = principio->siguiente;

  // Si al avanzar principio se queda en NULL, significa que la cola
  // se ha quedado vacia, asi que final tambien debe valer NULL.
  if(principio == NULL){
    final = NULL;
  }

  // Liberamos la memoria del nodo eliminado.
  delete aux;

  // Devolvemos el valor del usuario desencolado.
  return num;
}

/* 4. Funcion estaVacia()
 * Indica si la cola esta vacia.
 * Retorno: true si la cola esta vacia, false en caso contrario.
 * Precondicion: no tiene.
 * Complejidad temporal: O(1)
 * Complejidad espacial: O(1)
 */
bool Cola::estaVacia(){
  return (principio == NULL);
}

