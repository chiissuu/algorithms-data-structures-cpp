#pragma once
#include "ListaContigua.h"

// Clase que implementa una cola con prioridad mediante un monticulo (arbol binario completo en el cual la clave de cada nodo es menor que la de sus descendientes) e implementado sobre una lista contigua

class ColaPrioridad{
protected:

	ListaContigua vector; // El puntero que apunta a la zona de memoria donde empieza la lista contigua

public:

	/* 1. Funcion encolar(int nuevoElemento)
	* Descripcion: Inserta un nuevo elemento al final del monticulo y luego lo hace
	* ascender intercambiandolo con su padre mientras sea menor que este, hasta
	* restaurar la propiedad de monticulo.
	* Retorno: no devuelve ningun valor.
	* Precondicion: no tiene.
	* Complejidad temporal: O(log n)
	* Complejidad espacial: O(1)
	*/
	void encolar(int nuevoElemento);

	/* 2. Funcion desencolar()
	* Descripcion: Elimina y devuelve el elemento situado en la raiz del monticulo.
	* Para ello sustituye la raiz por el ultimo elemento, elimina ese ultimo elemento
	* y reestructura el monticulo.
	* Retorno: entero con el elemento desencolado.
	* Precondicion: assertdomjudge(!estaVacia());
	* Complejidad temporal: O(log n)
	* Complejidad espacial: O(1)
	*/
	int desencolar();

	/* 3. Funcion estaVacia()
	* Descripcion: Indica si la cola de prioridad esta vacia.
	* Retorno: true si no hay elementos, false en caso contrario.
	* Precondicion: no tiene.
	* Complejidad temporal: O(1)
	* Complejidad espacial: O(1)
	*/
	bool estaVacia();

protected:
	
	/* 4. Funcion reestructurar()
	* Descripcion: Reordena el monticulo despues de eliminar la raiz, haciendo
	* descender el elemento colocado en la raiz mientras sea mayor que alguno de
	* sus hijos.
	* Retorno: no devuelve ningun valor.
	* Precondicion: no tiene.
	* Complejidad temporal: O(log n)
	* Complejidad espacial: O(1)
	*/
	void reestructurar();
};

