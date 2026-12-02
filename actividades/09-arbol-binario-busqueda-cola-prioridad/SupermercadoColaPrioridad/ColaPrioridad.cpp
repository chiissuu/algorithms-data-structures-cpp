#include "ColaPrioridad.h"
#include "assertdomjudge.h"

// Cambios del anterior ejercicio a este:
// Cola simple: los elementos se atienden estrictamente en el mismo orden en que llegaron, es decir, 
// el primero en entrar es el primero en salir.
// Cola con prioridad: los elementos se atienden segun su prioridad, 
// de forma que sale antes el que tiene mayor prioridad aunque no haya sido el primero en llegar.

// Monticulo: es un arbol binario completo donde los nodos de abajo tienen valores mayores o iguales que los de arriba.

// La prioridad de cada cliente va a ser mayor si su numero es menor.

// En el fichero ColaPrioridad.h viene todas las explicaciones generales de las funciones, su retornos
// parametros, y complejidades tenporales y espaciales.
// En este fichero ColaPrioridad.cpp viene el codigo de esas funciones y se explican las lineas de ellas que creo necesarias,
// que sean conceptos nuevos o robustos.


// 1. Funcion encolar(int nuevoElemento)
void ColaPrioridad::encolar(int nuevoElemento){

  // Insertamos el nuevo elemento al final de la lista contigua.
  vector.insertarAlFinal(nuevoElemento);

  // Posicion del elemento recien insertado.
  int i = vector.getN() - 1; // -1 porque empieza desde es de 0 a 4 pero getn trabaja del 1 al 5.

  // Mientras no lleguemos a la raiz (posicion 0) y el elemento sea menor que su padre,
  // lo intercambiamos para que suba en el monticulo.
  while(i > 0){

    int padre = (i - 1) / 2; // En un monticulo guardado en vector, el padre del nodo en la posicion i esta en la posicion (i - 1) / 2.

    // Comprobar si el elemento nuevo debe subir en el montículo.
    if(vector.getValor(i) < vector.getValor(padre)){ // el padre debe ser menor o igual que sus hijos.

      int aux = vector.getValor(i); // valor dle hijo

      vector.setValor(i, vector.getValor(padre)); // posicion del padre en la posicion del hijo
      vector.setValor(padre, aux); // valor guardado del hijo en la posición del padre
      i = padre; // actualizar el iterador

    } else { // Si el hijo no es menor que el padre, 
            // entonces ya cumple la propiedad del montículo y no hace falta seguir subiendo
      break;
    }
  }
}

// 2. Funcion desencolar()
int ColaPrioridad::desencolar(){

  // Comprobamos que la cola no este vacia, ya que no se puede sacar un elemento si no hay ninguno.
  assertdomjudge(!estaVacia());

  // Guardamos el valor de la raiz, que es el primero que debe salir
  // porque en un monticulo minimo la raiz contiene el valor menor.
  int primero = vector.getValor(0);

  // Si solo hay un elemento en la cola, basta con eliminarlo y devolverlo.
  if(vector.getN() == 1){
    vector.eliminarAlFinal();
    return primero;
  }

  // Guardamos el ultimo elemento del vector.
  int ultimo = vector.getValor(vector.getN() - 1);

  // Colocamos ese ultimo elemento en la raiz para sustituir al que se elimina.
  vector.setValor(0, ultimo);

  // Eliminamos la ultima posicion del vector, que ahora queda repetida.
  vector.eliminarAlFinal();

  // Como al poner el ultimo en la raiz puede romperse la propiedad del monticulo,
  // se llama a reestructurar para recolocarlo en su posicion correcta.
  reestructurar();

  // Devolvemos el elemento que estaba en la raiz y que era el que debia salir primero.
  return primero;
}

// 3. Funcion estaVacia()
bool ColaPrioridad::estaVacia(){

  // Si el numero de elementos del vector es 0, significa que no hay ningun
  // usuario almacenado en la cola de prioridad.
  return (vector.getN() == 0);
}

// 4. Funcion reestructurar()
void ColaPrioridad::reestructurar(){
  int n = vector.getN(); // numero de elementos actuales del monticulo
  int i = 0; // empezamos por la raiz, que es la posicion que puede haber quedado mal colocada
  bool fin = false; // variable que indica cuando ya no hace falta seguir bajando el elemento

  // Hacemos descender el elemento en la raiz mientras rompa la propiedad
  // de monticulo.
  while(!fin){
    int hijoIzq = 2 * i + 1; // posicion del hijo izquierdo en un monticulo guardado en vector
    int hijoDer = 2 * i + 2; // posicion del hijo derecho en un monticulo guardado en vector

    // Si no tiene hijo izquierdo, no tiene ningun hijo y por tanto ya no puede bajar mas.
    if(hijoIzq >= n){
      fin = true;
    } else {
      // Primero suponemos que el hijo menor es el izquierdo.
      int hijoMenor = hijoIzq;

      // Si existe hijo derecho y es menor que el izquierdo,
      // entonces el menor de los dos hijos sera el derecho.
      if(hijoDer < n && vector.getValor(hijoDer) < vector.getValor(hijoIzq)){
        hijoMenor = hijoDer;
      }

      // Si el nodo actual es mayor que el hijo menor, se intercambian
      // porque en un monticulo minimo el padre debe ser menor o igual que sus hijos.
      if(vector.getValor(i) > vector.getValor(hijoMenor)){
        int aux = vector.getValor(i); // guardamos temporalmente el valor del padre
        vector.setValor(i, vector.getValor(hijoMenor)); // ponemos el hijo menor en la posicion del padre
        vector.setValor(hijoMenor, aux); // ponemos el antiguo padre en la posicion del hijo menor
        i = hijoMenor; // actualizamos i para seguir comprobando desde la nueva posicion del elemento
      } else {
        // Si el padre ya es menor o igual que su hijo menor,
        // entonces ya se cumple la propiedad del monticulo y se termina.
        fin = true;
      }
    }
  }
}

