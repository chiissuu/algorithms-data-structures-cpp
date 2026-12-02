#pragma once
#include "Nodo.h"

// �rbol binario de b�squeda. 
class ABB{

	Nodo *raiz; // Nodo del árbol binario de búsqueda
	int n; // Número total de nodos del arbol.

public:

	/* 1. Funcion ABB()
	 * Descripcion: Constructor del arbol binario de busqueda. Inicializa el
	 * puntero raiz a NULL y el numero de nodos a 0.
	 * Retorno: no devuelve ningun valor.
	 * Precondicion: ninguna.
	 * Complejidad temporal: O(1)
	 * Complejidad espacial: O(1)
	 */
	ABB();

	/* 2. Funcion insertar(int nuevoElemento)
	 * Descripcion: Inserta un nuevo elemento en el arbol en la posicion que le
	 * corresponde segun las reglas de un ABB. Si el elemento ya existe, no se inserta.
	 * Retorno: no devuelve ningun valor.
	 * Precondicion: ninguna.
	 * Complejidad temporal: O(h), siendo h la altura del arbol. O(n)
	 * Complejidad espacial: O(1)
	 */
	void insertar(int nuevoElemento);

	/* 3. Funcion buscar(int elementoABuscar)
	 * Descripcion: Busca un elemento en el arbol y devuelve un puntero al nodo
	 * que lo contiene si existe.
	 * Retorno: puntero al nodo encontrado o NULL si no existe.
	 * Precondicion: ninguna.
	 * Complejidad temporal: O(h), siendo h la altura del arbol. O(n)
	 * Complejidad espacial: O(h) por la recursion.
	 */
	Nodo *buscar(int elementoABuscar);

	/* 4. Funcion eliminar(int elementoAEliminar)
	 * Descripcion: Elimina del arbol el nodo cuyo contenido coincide con el
	 * valor indicado, si existe.
	 * Retorno: no devuelve ningun valor.
	 * Precondicion: ninguna.
	 * Complejidad temporal: O(h^2) en el peor caso. O(n^2) Se recorre dos veces para hacer comporbaciones
	 * Complejidad espacial: O(h) por la recursion.
	 */
	void eliminar(int elementoAEliminar);

	/* 5. Funcion imprimir()
	 * Descripcion: Muestra por pantalla el recorrido del arbol en el formato
	 * especificado. Si el arbol esta vacio, muestra VACIO.
	 * Retorno: no devuelve ningun valor.
	 * Precondicion: ninguna.
	 * Complejidad temporal: O(n)
	 * Complejidad espacial: O(h) por la recursion. O(n)
	 */
	void imprimir();

	/* 6. Funcion esABB()
	 * Descripcion: Comprueba si el arbol cumple las condiciones de un arbol
	 * binario de busqueda.
	 * Retorno: true si es ABB, false en caso contrario.
	 * Precondicion: ninguna.
	 * Complejidad temporal: O(n^2) en el peor caso. O(n^2) Se recorre dos veces para hacer comporbaciones
	 * Complejidad espacial: O(h) por la recursion. O(n)
	 */
	bool esABB();

	/* 7. Funcion esAVL()
	 * Descripcion: Comprueba si el arbol cumple las condiciones de un arbol AVL,
	 * es decir, si es un ABB y ademas esta balanceado.
	 * Retorno: true si es AVL, false en caso contrario.
	 * Precondicion: ninguna.
	 * Complejidad temporal: O(n^2) en el peor caso. O(n^2) Se recorre dos veces para hacer comporbaciones
	 * Complejidad espacial: O(h) por la recursion. O(n)
	 */
	bool esAVL();

	/* 8. Funcion leerArbol()
	 * Descripcion: Lee un arbol desde la entrada estandar utilizando el formato
	 * indicado en el enunciado y lo reconstruye recursivamente.
	 * Retorno: no devuelve ningun valor.
	 * Precondicion: ninguna.
	 * Complejidad temporal: O(n) 
	 * Complejidad espacial: O(h) por la recursion. O(n)
	 */ 
	void leerArbol();

	/* 9. Funcion ~ABB()
	 * Descripcion: Destructor del arbol. Libera de forma recursiva toda la
	 * memoria dinamica reservada para los nodos.
	 * Retorno: no devuelve ningun valor.
	 * Precondicion: ninguna.
	 * Complejidad temporal: O(n)
	 * Complejidad espacial: O(h) por la recursion. O(n)
	 */
	~ABB();

protected:

	/* 10. Funcion eliminarSubarbol(Nodo *raizSubarbol)
	 * Descripcion: Libera recursivamente todos los nodos del subarbol cuya raiz
	 * se pasa como parametro.
	 * Retorno: no devuelve ningun valor.
	 * Precondicion: ninguna.
	 * Complejidad temporal: O(n)
	 * Complejidad espacial: O(h) por la recursion. O(n)
	 */
	void eliminarSubarbol(Nodo *raizSubarbol);

	/* 11. Funcion buscarHueco(Nodo *raizSubarbol, int elementoAInsertar)
	 * Descripcion: Busca recursivamente el nodo padre bajo el que debe insertarse
	 * el nuevo elemento, o el propio nodo si ya existe.
	 * Retorno: puntero al nodo donde insertar o al nodo existente.
	 * Precondicion: raizSubarbol != NULL.
	 * Complejidad temporal: O(h). O(n)
	 * Complejidad espacial: O(h) por la recursion. O(n)
	 */
	Nodo *buscarHueco(Nodo *raizSubarbol, int elementoAInsertar);

	/* 12. Funcion buscarRecursivo(Nodo *raizSubarbol, int elementoABuscar)
	 * Descripcion: Busca recursivamente un elemento en el subarbol indicado.
	 * Retorno: puntero al nodo encontrado o NULL si no existe.
	 * Precondicion: ninguna.
	 * Complejidad temporal: O(h). O(n)
	 * Complejidad espacial: O(h) por la recursion. O(n)
	 */
	Nodo *buscarRecursivo(Nodo *raizSubarbol, int elementoABuscar);

	/* 13. Funcion buscarMaximo(Nodo *raizSubarbol)
	 * Descripcion: Devuelve el nodo con el valor maximo dentro del subarbol
	 * indicado.
	 * Retorno: puntero al nodo con valor maximo o NULL si el subarbol esta vacio.
	 * Precondicion: ninguna.
	 * Complejidad temporal: O(h). O(n)
	 * Complejidad espacial: O(h) por la recursion. O(n)
	 */
	Nodo *buscarMaximo(Nodo *raizSubarbol);

	/* 14. Funcion buscarMinimo(Nodo *raizSubarbol)
	 * Descripcion: Devuelve el nodo con el valor minimo dentro del subarbol
	 * indicado.
	 * Retorno: puntero al nodo con valor minimo o NULL si el subarbol esta vacio.
	 * Precondicion: ninguna.
	 * Complejidad temporal: O(h). O(n)
	 * Complejidad espacial: O(h) por la recursion. O(n)
	 */
	Nodo *buscarMinimo(Nodo *raizSubarbol);

	/* 15. Funcion eliminarNodo(Nodo *nodoParaEliminar)
	 * Descripcion: Elimina recursivamente el nodo indicado siguiendo las reglas
	 * descritas para hojas, nodos con un hijo y nodos con dos hijos.
	 * Retorno: no devuelve ningun valor.
	 * Precondicion: nodoParaEliminar != NULL.
	 * Complejidad temporal: O(h^2) en el peor caso. O(n^2) Se recorre dos veces para hacer comporbaciones
	 * Complejidad espacial: O(h) por la recursion. O(n)
	 */
	void eliminarNodo(Nodo *nodoParaEliminar);

	/* 16. Funcion alturaNodo(Nodo *raizSubarbol)
	 * Descripcion: Calcula la altura del subarbol cuya raiz se pasa como
	 * parametro. Un arbol vacio tiene altura -1 y una hoja altura 0.
	 * Retorno: altura del subarbol.
	 * Precondicion: ninguna.
	 * Complejidad temporal: O(n)
	 * Complejidad espacial: O(h) por la recursion. O(n)
	 */
	int alturaNodo(Nodo *raizSubarbol);

	/* 17. Funcion imprimirRecorrido(Nodo *raizSubarbol)
	 * Descripcion: Imprime recursivamente el recorrido del arbol en el formato
	 * especificado en el enunciado.
	 * Retorno: no devuelve ningun valor.
	 * Precondicion: raizSubarbol != NULL.
	 * Complejidad temporal: O(n)
	 * Complejidad espacial: O(h) por la recursion. O(n)
	 */
	void imprimirRecorrido(Nodo *raizSubarbol);

	/* 18. Funcion esSubABB(Nodo *raizSubarbol)
	 * Descripcion: Comprueba recursivamente si el subarbol indicado cumple las
	 * condiciones de un arbol binario de busqueda.
	 * Retorno: true si el subarbol es ABB, false en caso contrario.
	 * Precondicion: ninguna.
	 * Complejidad temporal: O(n^2) en el peor caso. O(n^2) Se recorre dos veces para hacer comporbaciones
	 * Complejidad espacial: O(h) por la recursion. O(n)
	 */
	bool esSubABB(Nodo *raizSubarbol);

	/* 19. Funcion esSubAVL(Nodo *raizSubarbol)
	 * Descripcion: Comprueba recursivamente si el subarbol indicado cumple la
	 * condicion de balance de un arbol AVL.
	 * Retorno: true si el subarbol esta balanceado, false en caso contrario.
	 * Precondicion: ninguna.
	 * Complejidad temporal: O(n^2) en el peor caso. O(n^2) Se recorre dos veces para hacer comporbaciones
	 * Complejidad espacial: O(h) por la recursion. O(n) 
	 */
	bool esSubAVL(Nodo *raizSubarbol);

	/* 20. Funcion leerSubarbol(Nodo *padre)
	 * Descripcion: Construye recursivamente un subarbol a partir de la entrada
	 * estandar, asignando correctamente el puntero al padre.
	 * Retorno: puntero a la raiz del subarbol creado o NULL si no hay nodo.
	 * Precondicion: ninguna.
	 * Complejidad temporal: O(n)
	 * Complejidad espacial: O(h) por la recursion. O(n)
	 */
	Nodo *leerSubarbol(Nodo *padre);
};

