#include "Cola.h"
#include <cassert> // Se ha cambiado el assertdomjudge de siempre al cassert proque en el anterior tambien se utilizaba y es lo mismo

// 1. Funcion Cola()
Cola::Cola(){
  principio = NULL;
  final = NULL;
}

// 2. Funcion encolar(int num)
void Cola::encolar(int num){

  Nodo *nuevo = new Nodo(num, NULL);

  if(estaVacia()){
    principio = nuevo;
    final = nuevo;
  } else {
    final->siguiente = nuevo;
    final = nuevo;
  }
}

// 3. Funcion desencolar()
int Cola::desencolar(){

  assert(!estaVacia());

  int num = principio->valor;

  Nodo *aux = principio;

  principio = principio->siguiente;

  if(principio == NULL){
    final = NULL;
  }

  delete aux;

  return num;
}

// 4. Funcion estaVacia()
bool Cola::estaVacia(){
  return (principio == NULL);
}

