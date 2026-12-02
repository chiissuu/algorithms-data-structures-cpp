#include <iostream>
#include "Pila.h"
#include "assertdomjudge.h"
using namespace std;

/* 1. Funcion Hanoi(int n, Pila *origen, Pila *destino, Pila *temporal)
 * Resuelve recursivamente el problema de las Torres de Hanoi moviendo n discos
 * desde la pila origen hasta la pila destino, usando la pila temporal como apoyo.
 * Retorno: no devuelve ningún valor.
 * Precondicion: assertdomjudge(n >= 0); assertdomjudge(origen != NULL && destino != NULL && temporal != NULL);
 * Complejidad temporal: O(2^n)
 * Complejidad espacial: O(n)
 */
void Hanoi(int n, Pila *origen, Pila *destino, Pila *temporal) {

  // Comprobamos las precondiciones: el número de discos no puede ser negativo
  assertdomjudge(n >= 0);

  // y las tres pilas deben existir
  assertdomjudge(origen != NULL && destino != NULL && temporal != NULL);

    // Caso base, si no hay discos que mover, no hacemos nada y terminamos
  if (n == 0) {
    return;
  }

  // Primer paso recursivo: movemos los n-1 discos superiores desde origen
  // hasta la pila temporal, usando destino como apoyo.
  Hanoi(n - 1, origen, temporal, destino);

  // Cuando ya solo queda el disco más grande en origen, lo desapilamos
  // de esa pila y lo apilamos en la pila destino.
  int disco = origen->desapilar();
  destino->apilar(disco);

  // Segundo paso recursivo: movemos los n-1 discos que habíamos dejado
  // en la pila temporal hacia la pila destino, usando origen como apoyo.
  Hanoi(n - 1, temporal, destino, origen);
}


int main(){  

  // Creamos las tres pilas que representan los tres postes del problema:
  // A sera el origen, B el auxiliar y C el destino.
  Pila *A=new Pila("A");
  Pila *B=new Pila("B");
  Pila *C=new Pila("C");

  // Leemos el numero de discos.
  int n;
  cin>>n;

  // Comprobamos la precondicion del problema: el numero de discos
  // debe ser positivo. Si n es 0 o menor, el programa muestra ERROR
  assertdomjudge(n > 0);

  // Apilamos los discos en el poste A de mayor a menor tamaño.
  // Así el disco más grande queda abajo y el más pequeño arriba, que es como empieza el problema de Hanoi.
  for(int i=n;i>0;i--){
    A->apilar(i);
  }

  // Resolvemos el problema moviendo todos los discos desde A hasta C,
  // usando B como poste auxiliar.
  Hanoi(n,A,C,B);
  
  // Destrcutor: Al final desapilamos todos los discos de C para liberar la memoria
  // reservada dinámicamente en la estructura de pila.
  for(int i=0;i<n;i++){
    C->desapilar();
  }
  
  return 0; 
}

