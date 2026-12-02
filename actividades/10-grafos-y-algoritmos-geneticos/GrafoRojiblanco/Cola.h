#include "Nodo.h" 

class Cola{
 private:
 
  Nodo *principio; // Puntero al primer nodo de la cola.
  Nodo *final;     // Puntero al ultimo nodo de la cola.

 public:

    /* 1. Funcion Cola()
    * Constructor de la cola. Inicializa los punteros principio y final a NULL.
    * Retorno: no devuelve ningun valor.
    * Precondicion: no tiene.
    * Complejidad temporal: O(1)
    * Complejidad espacial: O(1)
    */
  Cola();

  /* 2. Funcion encolar(int num)
    * Inserta un nuevo valor al final de la cola.
    * Retorno: no devuelve ningun valor.
    * Precondicion: no tiene.
    * Complejidad temporal: O(1)
    * Complejidad espacial: O(1)
    */
  void encolar(int num); 
  
  /* 3. Funcion desencolar()
    * Elimina el valor situado al principio de la cola y lo devuelve.
    * Retorno: entero con el valor desencolado.
    * Precondicion: assert(!estaVacia());
    * Complejidad temporal: O(1)
    * Complejidad espacial: O(1)
    */
  int desencolar();

  /* 4. Funcion estaVacia()
    * Indica si la cola esta vacia.
    * Retorno: true si la cola esta vacia, false en caso contrario.
    * Precondicion: no tiene.
    * Complejidad temporal: O(1)
    * Complejidad espacial: O(1)
    */
  bool estaVacia();  
};

