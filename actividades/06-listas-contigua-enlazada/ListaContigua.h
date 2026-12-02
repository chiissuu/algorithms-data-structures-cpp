#pragma once // se usa para evitar que un archivo de cabecera (.h o .hpp) se incluya más de una vez en un mismo archivo de compilación.

class ListaContigua{	
 private:

 	// Puntero al array dinámico donde se almacenan los elementos de la lista de forma contigua.
	int *vector;

	// Número actual de elementos almacenados en la lista.
	int n;

	// Número máximo de elementos que puede almacenar actualmente el array sin redimensionarse.
	int capacidad;

	// Cantidad en la que aumenta o disminuye la capacidad cuando es necesario redimensionar la lista.
	int incremento; 

 public:

	/* Función ListaContigua(int incremento). Inicializa una lista vacía.
		Parámetro: incremento, cantidad en la que crecerá o disminuirá la capacidad del array.
		Retorno: Ninguno.
		Precondicion: incremento > 0.
		Complejidad Temporal: O(1)
		Complejidad Espacial: O(1)
	*/
	ListaContigua(int incremento);

	/* Función int getValor(int posicion). Devuelve el valor almacenado en una posición de la lista.
		Parámetro: posicion, índice del elemento que se quiere consultar.
		Retorno: El valor almacenado en la posición indicada.
		Precondicion: 0 <= posicion < n.
		Complejidad Temporal: O(1)
		Complejidad Espacial: O(1)
	*/
	int getValor(int posicion);

	/* Función void setValor(int posicion, int nuevoValor). Modifica el valor de una posición de la lista.
		Parámetro: posicion, índice del elemento que se quiere modificar; nuevoValor, valor que se quiere asignar.
		Retorno: Ninguno.
		Precondicion: 0 <= posicion < n.
		Complejidad Temporal: O(1)
		Complejidad Espacial: O(1)
	*/
	void setValor(int posicion, int nuevoValor);

	/* Función int getN(). Devuelve el número actual de elementos de la lista.
		Parámetro: Ninguno.
		Retorno: Número de elementos almacenados en la lista.
		Precondicion: Ninguna.
		Complejidad Temporal: O(1)
		Complejidad Espacial: O(1)
	*/
	int getN(); 

	/* Función int getCapacidad(). Devuelve la capacidad máxima actual de la lista.
		Parámetro: Ninguno.
		Retorno: Capacidad actual del array dinámico.
		Precondicion: Ninguna.
		Complejidad Temporal: O(1)
		Complejidad Espacial: O(1)
	*/
	int getCapacidad(); 

	/* Función void insertar(int posicion, int nuevoValor). Inserta un nuevo elemento en la posición indicada.
		Parámetro: posicion, índice donde se insertará el nuevo elemento; nuevoValor, valor a insertar.
		Retorno: Ninguno.
		Precondicion: 0 <= posicion <= n.
		Complejidad Temporal: O(n)
		Complejidad Espacial: O(1) si no hay redimensión, O(n) si se redimensiona.
	*/
	void insertar(int posicion, int nuevoValor);

	/* Función void eliminar(int posicion). Elimina el elemento de la posición indicada.
		Parámetro: posicion, índice del elemento que se quiere eliminar.
		Retorno: Ninguno.
		Precondicion: 0 <= posicion < n.
		Complejidad Temporal: O(n)
		Complejidad Espacial: O(1) si no hay redimensión, O(n) si se redimensiona.
	*/
	void eliminar(int posicion);

	/* Función void concatenar(ListaContigua *listaAConcatenar). Añade al final de la lista todos los elementos de otra lista.
		Parámetro: listaAConcatenar, puntero a la lista cuyos elementos se van a añadir.
		Retorno: Ninguno.
		Precondicion: listaAConcatenar != nullptr.
		Complejidad Temporal: O(n*m) en este diseño, al insertar uno a uno; donde m es el número de elementos a concatenar.
		Complejidad Espacial: O(1) adicional, salvo redimensiones.
	*/
	void concatenar(ListaContigua *listaAConcatenar);

	/* Función int buscar(int elementoABuscar). Busca un elemento en la lista.
		Parámetro: elementoABuscar, valor que se desea localizar.
		Retorno: La posición del elemento si se encuentra; -1 en caso contrario.
		Precondicion: Ninguna.
		Complejidad Temporal: O(n)
		Complejidad Espacial: O(1)
	*/
	int buscar(int elementoABuscar);

	/* Función ~ListaContigua(). Libera la memoria dinámica reservada por la lista.
		Parámetro: Ninguno.
		Retorno: Ninguno.
		Precondicion: Ninguna.
		Complejidad Temporal: O(1)
		Complejidad Espacial: O(1)
	*/
	~ListaContigua();
};

