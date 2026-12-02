#include "ABB.h"
#include "assertdomjudge.h"
#include "iostream"

using namespace std;

// Definición de conceptos para el programa:
//
// Un árbol binario de búsqueda (ABB, o BST en inglés) es una 
// estructura de datos formada por nodos conectados entre sí.
// Cada nodo guarda un valor, y cumple esta regla:
// · todos los valores del subárbol izquierdo son menores que el nodo
// · todos los valores del subárbol izquierdo son menores que el nodo
// Ejemplo:    8
//            / \
//           3   10
//          / \    \
//         1   6    14
// Condicion ABB: para cada nodo, todos los valores de su subarbol izquierdo son menores y todos los de su subarbol derecho son mayores que el nodo actual.
// Condicion AVL: ademas de cumplir la condicion ABB, para cada nodo la diferencia entre la altura del subarbol izquierdo y del derecho no puede ser mayor que 1.

// En el fichero ABB.h viene todas las explicaciones generales de las funciones, su retornos
// parametros, y complejidades tenporales y espaciales.
// En este fichero viene el codigo de esas funciones y se explican las lineas de ellas que creo necesarias,
// que sean conceptos nuevos o robustos.

// 1. Constructor de la clase ABB.
ABB::ABB(){
  raiz = NULL; // primer nodo del arbol
  n = 0;
}

// 2. Destructor de la clase ABB.
ABB::~ABB(){
  eliminarSubarbol(raiz); // llama a la funcion recursiva para eliminar todos los nodos debajo de la raiz
  raiz = NULL;
  n = 0;
}

// 3. Elimina recursivamente todos los nodos de un subarbol.
void ABB::eliminarSubarbol(Nodo *raizSubarbol){

  if (raizSubarbol != NULL){ // Si uno de los nodos hijos es NULL, se salta la recursividad.
    eliminarSubarbol(raizSubarbol->hijoIzquierdo); // Se aplica la misma funcion para los nods de la izquierda hijos
    eliminarSubarbol(raizSubarbol->hijoDerecho); // Se aplica la misma funcion para los nods de la derecha hijos
    delete raizSubarbol; // cuando se sale de la recursividad de borra el original raizSubarbol
  }

}

// 4. Busca el hueco adecuado donde insertar un nuevo elemento.
Nodo *ABB::buscarHueco(Nodo *raizSubarbol, int elementoAInsertar){

  // SI el numero que queremos insertar ya esta en el nodo actual se devuelve el nodo actual
  if (elementoAInsertar == raizSubarbol->contenido){
    return raizSubarbol;
  }

  // SI numero a insertar es menor al valor de nodo actual, debe ir en el lado izquirdo de ese nodo.
  if (elementoAInsertar < raizSubarbol->contenido){
    if (raizSubarbol->hijoIzquierdo == NULL){ // Si el nodo actual no tiene nodo izquierdo tenemos hueco
      return raizSubarbol;
    } else { // Y si tiene nodo izquiero se aplica recursividad a este hasta encontrar un hueco.
      return buscarHueco(raizSubarbol->hijoIzquierdo, elementoAInsertar);
    }
  } else { // Si es mayor 
    if (raizSubarbol->hijoDerecho == NULL){ // SI el nodo actual no tiene nodo derecho, se utiliza este hueco
      return raizSubarbol;
    } else { // Y si tiene se hace recursividad a este hijo derecho ahsta hallar hueco.
      return buscarHueco(raizSubarbol->hijoDerecho, elementoAInsertar);
    }
  }
}

// 5. Inserta un nuevo elemento en el arbol si no existe previamente.
void ABB::insertar(int nuevoElemento){

  // Si el arbol esta vacio, se crea un nuevo nodo raiz con el elemento a insertar.  
  if (raiz == NULL){
    raiz = new Nodo;
    raiz->contenido = nuevoElemento;
    raiz->padre = NULL;
    raiz->hijoIzquierdo = NULL;
    raiz->hijoDerecho = NULL;
    n++;
    return;
  }

  // Si el arbol no esta vacio vamos a buscar un hueco. Vamos a llamarle padre porque
  // la fucnion puede devolver un nodo que ya contiene nuevoElemento o el nodo que sera padre del nuevo nodo.
  Nodo *padre = buscarHueco(raiz, nuevoElemento);

  // Verificamos que si lo que devuelve es un nodo que ya contiene nuevoElemento, donde ya no hay que hacer nada mas.
  // Esto se hace ya que si en el arbol ya hay un 3, uy se inserta un 3, pues no se hace anda ya que ya estaba.
  if (padre->contenido == nuevoElemento){
    return;
  }

  // Y si no hay ningun nodo con el mismo valor que nuevoElemento se crea un nodo nuevo. 
  Nodo *nuevo = new Nodo;
  nuevo->contenido = nuevoElemento;
  nuevo->padre = padre; // ahce que el nuevo nodo apunte a al nodo padre hallado en buscarHueco.
  nuevo->hijoIzquierdo = NULL;
  nuevo->hijoDerecho = NULL;

  // Ahora se va a conectar el este nuevo nodo al arbol.
  // SI el valor del nuevo nodo es menor al del padre va a la izquierda
  if (nuevoElemento < padre->contenido){
    padre->hijoIzquierdo = nuevo; // Y se asigna como hijo i del padre
  } else { // Si es mayor a la derecha
    padre->hijoDerecho = nuevo;// Y se asigna como hijo d del padre
  }

  n++; // Se incremneta el numero de nodos/elementos.
}

// 6. Busca recursivamente un elemento en un subarbol.
Nodo *ABB::buscarRecursivo(Nodo *raizSubarbol, int elementoABuscar){

  // SI no hay nodo el elemento no esta. Si se llega con al recursividad a un hijo NULL por ejemplo.
  if (raizSubarbol == NULL){
    return NULL;
  }

  //Se comprueba si el nodo actual tiene le valor que buscamos, si lo tiene se devuelve el nodo que contiene el elemento a buscar.
  if (raizSubarbol->contenido == elementoABuscar){
    return raizSubarbol;
  }

  // Se decide si seguir por la ziquierda , menor o por la derecha, mayor
  if (elementoABuscar < raizSubarbol->contenido){
    return buscarRecursivo(raizSubarbol->hijoIzquierdo, elementoABuscar);
  } else {
    return buscarRecursivo(raizSubarbol->hijoDerecho, elementoABuscar);
  }
}

// 7. Busca un elemento en el arbol a partir de la raiz.
Nodo *ABB::buscar(int elementoABuscar){
  return buscarRecursivo(raiz, elementoABuscar); // Se llama a la funcion buscarRecersivo con el nood de la raiz, el primero del arbol.
}

// 8. Busca el nodo con el valor maximo de un subarbol.
Nodo *ABB::buscarMaximo(Nodo *raizSubarbol){

  // Si no existe el nodo incila no hay nada que buscar
  if (raizSubarbol == NULL){
    return NULL;
  }

  // SI ya esta en el nodo de mas de la derecha, el cual no tiene un hijo derecho, estamos en elo nodo mayor de todos.
  if (raizSubarbol->hijoDerecho == NULL){
    return raizSubarbol;
  } else { // si no estamos ay ene el nodo con el valor mas alto llamamos al la funcon de nuevo con el hijo derecho
    return buscarMaximo(raizSubarbol->hijoDerecho);
  }
}

// 9. Busca el nodo con el valor minimo de un subarbol.
// Lo mismo que la funcion de buscar el valor maximo pero con el hijo izquierod que es el de los avlores menores.
Nodo *ABB::buscarMinimo(Nodo *raizSubarbol){
  if (raizSubarbol == NULL){
    return NULL;
  }

  if (raizSubarbol->hijoIzquierdo == NULL){
    return raizSubarbol;
  } else {
    return buscarMinimo(raizSubarbol->hijoIzquierdo);
  }
}

// 10. Calcula la altura de un nodo o subarbol.
int ABB::alturaNodo(Nodo *raizSubarbol){

  // Si no hay nodo, el subarbol esta vacio, su altura es -1.
  if (raizSubarbol == NULL){
    return -1;
  }

  //Se calcula la altura izquierda y derecha desde ese nodo, llamando recursivamnete a la funcion
  int alturaIzq = alturaNodo(raizSubarbol->hijoIzquierdo);
  int alturaDer = alturaNodo(raizSubarbol->hijoDerecho);

  // Devuelve la mayor de las dos alturas mas uno por el nodo actual.
  if (alturaIzq > alturaDer){
    return alturaIzq + 1;
  } else {
    return alturaDer + 1;
  }
}

// 11. Elimina un nodo del arbol siguiendo las reglas del ABB.
void ABB::eliminarNodo(Nodo *nodoParaEliminar){

  assertdomjudge(nodoParaEliminar != NULL); // Verifica que el nodo que se quiere eliminar existe.

  // Caso 1: si el nodo no tiene hijos.
  if (nodoParaEliminar->hijoIzquierdo == NULL && nodoParaEliminar->hijoDerecho == NULL){
    Nodo *padre = nodoParaEliminar->padre; // Guardamos el padre del nodo a eliminar.

    // Si no tiene padre, significa que el nodo a borrar es la raiz.
    if (padre == NULL){
      raiz = NULL;
    } else { // Si tiene padre, hay que desconectar el nodo del padre.
      if (padre->hijoIzquierdo == nodoParaEliminar){
        padre->hijoIzquierdo = NULL; // Si era el hijo izquierdo, se pone a NULL.
      } else {
        padre->hijoDerecho = NULL; // Si era el hijo derecho, se pone a NULL.
      }
    }

    delete nodoParaEliminar; // Se borra el nodo de memoria.
    n--; // Se decrementa el numero total de nodos.
    return;
  }

  // Caso 2: si solo tiene hijo izquierdo.
  if (nodoParaEliminar->hijoIzquierdo != NULL && nodoParaEliminar->hijoDerecho == NULL){
    Nodo *maximo = buscarMaximo(nodoParaEliminar->hijoIzquierdo); // Se busca el mayor del subarbol izquierdo.
    int aux = nodoParaEliminar->contenido;
    nodoParaEliminar->contenido = maximo->contenido; // Se intercambian los valores.
    maximo->contenido = aux;
    eliminarNodo(maximo); // Se elimina recursivamente el nodo que ahora tiene el valor repetido.
    return;
  }

  // Caso 3: si solo tiene hijo derecho.
  if (nodoParaEliminar->hijoIzquierdo == NULL &&
      nodoParaEliminar->hijoDerecho != NULL){
    Nodo *minimo = buscarMinimo(nodoParaEliminar->hijoDerecho); // Se busca el menor del subarbol derecho.
    int aux = nodoParaEliminar->contenido;
    nodoParaEliminar->contenido = minimo->contenido; // Se intercambian los valores.
    minimo->contenido = aux;
    eliminarNodo(minimo); // Se elimina recursivamente el nodo que ahora tiene el valor repetido.
    return;
  }

  // Caso 4: si tiene los dos hijos.
  int alturaIzq = alturaNodo(nodoParaEliminar->hijoIzquierdo); // Se calcula la altura del subarbol izquierdo.
  int alturaDer = alturaNodo(nodoParaEliminar->hijoDerecho); // Se calcula la altura del subarbol derecho.

  // Si el subarbol izquierdo es mas alto o igual, se usa el maximo de la izquierda.
  if (alturaIzq >= alturaDer){
    Nodo *maximo = buscarMaximo(nodoParaEliminar->hijoIzquierdo);
    int aux = nodoParaEliminar->contenido;
    nodoParaEliminar->contenido = maximo->contenido; // Se intercambian los valores.
    maximo->contenido = aux;
    eliminarNodo(maximo); // Se elimina despues el nodo intercambiado.
  } else {
    // Si el subarbol derecho es mas alto, se usa el minimo de la derecha.
    Nodo *minimo = buscarMinimo(nodoParaEliminar->hijoDerecho);
    int aux = nodoParaEliminar->contenido;
    nodoParaEliminar->contenido = minimo->contenido; // Se intercambian los valores.
    minimo->contenido = aux;
    eliminarNodo(minimo); // Se elimina despues el nodo intercambiado.
  }
}

// 12. Elimina del arbol el elemento indicado si existe.
void ABB::eliminar(int elementoAEliminar){

  Nodo *nodo = buscar(elementoAEliminar); // Primero se busca el nodo que contiene el valor a eliminar.

  if (nodo != NULL){
    eliminarNodo(nodo); // Si existe, se llama a la funcion que elimina el nodo.
  }

}

// 13. Comprueba recursivamente si un subarbol cumple la propiedad de ABB.
bool ABB::esSubABB(Nodo *raizSubarbol){

  // Si el subarbol esta vacio, se considera correcto.
  if (raizSubarbol == NULL){
    return true; 
  }

  // Si existe hijo izquierdo, el mayor valor de ese subarbol debe ser menor que el nodo actual.
  if (raizSubarbol->hijoIzquierdo != NULL){
    Nodo *maxIzq = buscarMaximo(raizSubarbol->hijoIzquierdo);
    if (maxIzq->contenido >= raizSubarbol->contenido){
      return false; // Si no se cumple, ya no es ABB.
    }
  }

  // Si existe hijo derecho, el menor valor de ese subarbol debe ser mayor que el nodo actual
  if (raizSubarbol->hijoDerecho != NULL){
    Nodo *minDer = buscarMinimo(raizSubarbol->hijoDerecho);
    if (minDer->contenido <= raizSubarbol->contenido){
      return false; // Si no se cumple, ya no es ABB.
    }
  }

  // Si en este nodo se cumple, se sigue comprobando recursivamente izquierda y derecha
  return esSubABB(raizSubarbol->hijoIzquierdo) && esSubABB(raizSubarbol->hijoDerecho);
}

// 14. Comprueba si el arbol completo es un ABB.
bool ABB::esABB(){
  return esSubABB(raiz); // Se llama a la comprobacion empezando desde la raiz del arbol.
}

// 15. Comprueba recursivamente si un subarbol cumple la condicion AVL, que este balanceado.
bool ABB::esSubAVL(Nodo *raizSubarbol){

  // Si el subarbol esta vacio, se considera balanceado.
  if (raizSubarbol == NULL){
    return true; 
  }

  int alturaIzq = alturaNodo(raizSubarbol->hijoIzquierdo); // Se calcula la altura izquierda.
  int alturaDer = alturaNodo(raizSubarbol->hijoDerecho); // Se calcula la altura derecha.
  int diferencia = alturaIzq - alturaDer; // Se obtiene la diferencia de alturas.

  // Si la diferencia de alturas es mayor que 1 o menor que -1, no es AVL.
  if (diferencia < -1 || diferencia > 1){
    return false;
  }

  // Si este nodo cumple la condicion, se comprueba tambien en sus hijos.
  return esSubAVL(raizSubarbol->hijoIzquierdo) && esSubAVL(raizSubarbol->hijoDerecho);
}

// 16. Comprueba si el arbol completo es AVL.
bool ABB::esAVL(){
  return esABB() && esSubAVL(raiz); // Para ser AVL debe ser ABB y ademas estar balanceado.
}

// 17. Imprime el arbol o muestra VACIO si no tiene nodos.
void ABB::imprimir(){
  if (raiz == NULL){
    cout << "VACIO" << endl; // Si el arbol no tiene raiz, se muestra VACIO.
  } else {
    imprimirRecorrido(raiz); // Si no esta vacio, se imprime desde la raiz.
  }
}

// 18. Imprime recursivamente el recorrido del subarbol.
void ABB::imprimirRecorrido(Nodo *raizSubarbol){
  cout << raizSubarbol->contenido << endl; // Primero se imprime el contenido del nodo actual.

  // Si tiene hijo izquierdo, se imprime una I y luego se sigue por ese subarbol.
  if (raizSubarbol->hijoIzquierdo != NULL){
    cout << "I";
    imprimirRecorrido(raizSubarbol->hijoIzquierdo);
    cout << endl;
  }

  // Si tiene hijo derecho, se imprime una D y luego se sigue por ese subarbol.
  if (raizSubarbol->hijoDerecho != NULL){
    cout << "D";
    imprimirRecorrido(raizSubarbol->hijoDerecho);
    cout << endl;
  }
}

// 19. Lee un arbol completo desde la entrada estandar.
void ABB::leerArbol(){
  eliminarSubarbol(raiz); // Si habia un arbol anterior, primero se elimina.
  raiz = NULL; // Se reinicia la raiz.
  n = 0; // Se reinicia el numero de nodos.
  raiz = leerSubarbol(NULL); // Se construye el nuevo arbol desde la raiz, que no tiene padre.
}

// 20. Lee recursivamente un subarbol desde la entrada estandar.
Nodo *ABB::leerSubarbol(Nodo *padre){
  int contenido;
  cin >> contenido; // Se lee el valor del nodo actual.

  // Si el valor es mayor o igual que 0, se crea un nodo.
  if (contenido >= 0){
    Nodo *arbol = new Nodo;
    arbol->contenido = contenido; // Se guarda el contenido del nodo.
    arbol->hijoIzquierdo = leerSubarbol(arbol); // Se construye recursivamente el hijo izquierdo.
    arbol->hijoDerecho = leerSubarbol(arbol); // Se construye recursivamente el hijo derecho.
    arbol->padre = padre; // Se asigna el padre del nodo actual.
    n++; // Se incrementa el numero de nodos del arbol.
    return arbol; // Se devuelve el nodo creado.
  } else {
    return NULL; // Si el valor es negativo, significa que no hay nodo en esa posicion.
  }
}

