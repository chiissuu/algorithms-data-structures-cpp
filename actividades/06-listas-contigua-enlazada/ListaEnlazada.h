#pragma once // Se usa para evitar que un archivo de cabecera (.h o .hpp) se incluya más de una vez en un mismo archivo de compilación.
#include "Nodo.h" // Se importa la estructura que representa un nodo de una lista enlazada, no hace falta importarlo en el .cpp solo en el .h

class ListaEnlazada{
 private:

 	// Puntero al primer nodo de la lista enlazada.
	// A partir de este nodo se accede al resto de la lista siguiendo los punteros siguienteNodo.
	Nodo *lista; 

	// Número actual de elementos (nodos) almacenados en la lista.
	int n; 

	/* Función Nodo* getNodo(int posicion);
		Explicación: Devuelve un puntero al nodo situado en la posición indicada,
		recorriendo la lista desde el primer nodo hasta alcanzarla.
		Parámetro: posicion, posición del nodo que se desea obtener.
		Retorno: Puntero al nodo situado en la posición indicada.
		Precondicion: 0 <= posicion < n.
		Complejidad Temporal: O(n)
		Complejidad Espacial: O(1)
	*/
	Nodo * getNodo (int posicion); 

 public:

	/* Función ListaEnlazada();
		Explicación: Constructor de la clase. Crea una lista enlazada vacía, inicializando
		el puntero al primer nodo a nullptr y el número de elementos a 0.
		Parámetro: Ninguno.
		Retorno: Ninguno.
		Precondicion: Ninguna.
		Complejidad Temporal: O(1)
		Complejidad Espacial: O(1)
	*/
	ListaEnlazada();

	/* Función ~ListaEnlazada();
		Explicación: Destructor de la clase. Recorre la lista enlazada liberando la memoria
		reservada dinámicamente por cada nodo, hasta dejar la lista vacía.
		Parámetro: Ninguno.
		Retorno: Ninguno.
		Precondicion: Ninguna.
		Complejidad Temporal: O(n)
		Complejidad Espacial: O(1)
	*/
	~ListaEnlazada();

	/* Función int getValor(int posicion);
		Explicación: Devuelve el valor almacenado en el nodo situado en la posición indicada.
		Para ello, recorre la lista hasta encontrar dicho nodo mediante getNodo.
		Parámetro: posicion, posición del nodo cuyo valor se quiere consultar.
		Retorno: El valor almacenado en el nodo de la posición indicada.
		Precondicion: 0 <= posicion < n.
		Complejidad Temporal: O(n)
		Complejidad Espacial: O(1)
	*/
	int getValor(int posicion);

	/* Función void setValor(int posicion, int nuevoValor);
		Explicación: Modifica el valor almacenado en el nodo situado en la posición indicada.
		Para ello, localiza el nodo mediante getNodo y cambia su campo elemento.
		Parámetro: posicion, posición del nodo que se quiere modificar;
		nuevoValor, nuevo valor que se asignará al nodo.
		Retorno: Ninguno.
		Precondicion: 0 <= posicion < n.
		Complejidad Temporal: O(n)
		Complejidad Espacial: O(1)
	*/
	void setValor(int posicion, int nuevoValor);

	/* Función void setValor(int posicion, int nuevoValor);
		Explicación: Modifica el valor almacenado en el nodo situado en la posición indicada.
		Para ello, localiza el nodo mediante getNodo y cambia su campo elemento.
		Parámetro: posicion, posición del nodo que se quiere modificar;
		nuevoValor, nuevo valor que se asignará al nodo.
		Retorno: Ninguno.
		Precondicion: 0 <= posicion < n.
		Complejidad Temporal: O(n)
		Complejidad Espacial: O(1)
	*/
	int getN(); 

	/* Función int getN();
		Explicación: Devuelve el número actual de nodos almacenados en la lista enlazada.
		Parámetro: Ninguno.
		Retorno: Número de elementos de la lista.
		Precondicion: Ninguna.
		Complejidad Temporal: O(1)
		Complejidad Espacial: O(1)
	*/
	void insertar (int posicion, int nuevoValor);

	/* Función void eliminar(int posicion);
		Explicación: Elimina el nodo situado en la posición indicada de la lista.
		Si la posición es 0, se elimina el primer nodo. En otro caso, se localiza
		el nodo anterior y se reajustan los punteros para saltar el nodo eliminado.
		Después se libera la memoria del nodo borrado.
		Parámetro: posicion, posición del nodo que se quiere eliminar.
		Retorno: Ninguno.
		Precondicion: 0 <= posicion < n.
		Complejidad Temporal: O(n)
		Complejidad Espacial: O(1)
	*/
	void eliminar (int posicion);


	/* Función void concatenar(ListaEnlazada *listaAConcatenar);
		Explicación: Añade al final de la lista actual todos los elementos de otra lista.
		Recorre la lista pasada por parámetro e inserta, uno a uno, nuevos nodos con
		los mismos valores al final de la lista actual.
		Parámetro: listaAConcatenar, puntero a la lista cuyos elementos se van a añadir.
		Retorno: Ninguno.
		Precondicion: listaAConcatenar != nullptr.
		Complejidad Temporal: O(n*m)
		Complejidad Espacial: O(1)
	*/
	void concatenar(ListaEnlazada *listaAConcatenar);

	/* Función int buscar(int elementoABuscar);
		Explicación: Recorre secuencialmente la lista enlazada buscando el valor indicado.
		Si lo encuentra, devuelve la posición del primer nodo que lo contiene; en caso
		contrario, devuelve -1.
		Parámetro: elementoABuscar, valor que se desea localizar en la lista.
		Retorno: La posición del elemento si se encuentra, o -1 si no está en la lista.
		Precondicion: Ninguna.
		Complejidad Temporal: O(n)
		Complejidad Espacial: O(1)
	*/
	int buscar(int elementoABuscar);
};

