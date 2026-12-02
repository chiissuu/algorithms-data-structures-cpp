#include "Pila.h"
#include "assertdomjudge.h"

/* 1. Funcion Pila(string name)
 * Constructor de la pila. Inicializa la cima a NULL y asigna el nombre indicado.
 * Retorno: no devuelve ningún valor.
 * Precondicion: no tiene.
 * Complejidad temporal: O(1)
 * Complejidad espacial: O(1)
 */
Pila::Pila(string name){
  cima = NULL;
  this->name = name;
}

/* 2. Funcion nombrePila()
 * Devuelve el nombre de la pila.
 * Retorno: string con el nombre de la pila.
 * Precondicion: no tiene.
 * Complejidad temporal: O(1)
 * Complejidad espacial: O(1)
 */
std::string Pila::nombrePila(){ // std::string, para cadenas de caracateres en metodos de clases c++
  return name;
}

/* 3. Funcion apilar(int num)
 * Inserta un disco en la cima de la pila e imprime el movimiento realizado.
 * Retorno: no devuelve ningún valor.
 * Precondicion: no tiene.
 * Complejidad temporal: O(1)
 * Complejidad espacial: O(1)
 */
void Pila::apilar(int num){

  // Creamos un nuevo nodo con el valor num y hacemos que su siguiente
  // sea la antigua cima de la pila, para que quede enlazado con el resto.
  Nodo *nuevo = new Nodo(num, cima);

  // Actualizamos la cima para que ahora apunte al nuevo nodo,
  // que pasa a ser el primero de la pila.
  cima = nuevo;

  // Mostramos por pantalla qué disco se ha apilado y en qué poste.
  cout << "Apilando disco " << num << " en poste " << name << endl;
}

/* 4. Funcion desapilar()
 * Extrae el disco situado en la cima de la pila, imprime el movimiento realizado y devuelve su valor.
 * Retorno: entero con el valor del disco desapilado.
 * Precondicion: assertdomjudge(!estaVacia());
 * Complejidad temporal: O(1)
 * Complejidad espacial: O(1)
 */
int Pila::desapilar(){

  // precondición que dice que la pila no se puede desapilar si esta vacia, true se puede flase no
  assertdomjudge(!estaVacia()); 

  // guardamos en num el valor del nodo que está en la cima, que es el disco
  // que vamos a quitar y el que después devolverá la función.
  int num = cima->valor;

  // creamos un puntero auxiliar que apunte al nodo de la cima actual
  Nodo *aux = cima;

  // hacemos que la cima pase a ser el siguiente nodo de la pila,
  // quitamos el primer nodo de la estructura.
  cima = cima->siguiente;

  // mostramos por pantalla que disco se ha desapilado y de que poste
  cout << "Desapilando disco " << num << " del poste " << name << endl;

  // liberamos la memoria del nodo que hemos quitado.
  delete aux;

  // devolvemos el valor del disco desapilado.
  return num;
}

/* 5. Funcion estaVacia()
 * Indica si la pila está vacía.
 * Retorno: true si la pila está vacía, false en caso contrario.
 * Precondicion: no tiene.
 * Complejidad temporal: O(1)
 * Complejidad espacial: O(1)
 */
bool Pila::estaVacia(){
  return (cima == NULL);
}

