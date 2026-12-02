#ifndef MATRIZ_H
#define MATRIZ_H

using namespace std;

class Matriz {
 private:
 	int n_filas;
	int n_columnas;

	double **matriz;

 public:

/* Constructor por defecto. Crea una matriz vacía.
	   Parámetro: Ninguno
	   Retorno: Ninguno
	   Precondicion: Ninguna
	   Complejidad Temporal: O(1)
	   Complejidad Espacial: O(1)
	   O(1)
*/

  Matriz();


/* Constructor con dimensiones. Crea una matriz con n_filas y n_columnas.
	   Parámetro: número de filas y número de columnas
	   Retorno: Ninguno
	   Precondicion: n_filas >= 0 y n_columnas >= 0
	   Complejidad Temporal: O(n_filas)
	   Complejidad Espacial: O(n_filas*n_columnas)
	   O(n)
*/

  Matriz(int n_filas, int n_columnas);


/* Constructor copia. Crea una matriz igual a la pasada por parámetro.
	   Parámetro: matriz origen
	   Retorno: Ninguno
	   Precondicion: Ninguna (se asume matriz válida)
	   Complejidad Temporal: O(n_filas*n_columnas)
	   Complejidad Espacial: O(n_filas*n_columnas)
	   O(n2)
*/

  Matriz(const Matriz &otra);


/* Destructor. Libera la memoria reservada dinámicamente.
	   Parámetro: Ninguno
	   Retorno: Ninguno
	   Precondicion: Ninguna
	   Complejidad Temporal: O(n_filas)
	   Complejidad Espacial: O(1)
	   O(n)
*/

  ~Matriz();


/* Sobrecarga del operador suma. Suma dos matrices y devuelve una nueva matriz resultado.
	   Parámetro: matriz a sumar
	   Retorno: matriz resultado de la suma
	   Precondicion: mismas dimensiones (n_filas y n_columnas iguales en ambas)
	   Complejidad Temporal: O(n_filas*n_columnas)
	   Complejidad Espacial: O(n_filas*n_columnas)
	   O(n2)
*/

  Matriz operator+(const Matriz &otra) const;


/* Sobrecarga del operador resta. Resta dos matrices y devuelve una nueva matriz resultado.
	   Parámetro: matriz a restar
	   Retorno: matriz resultado de la resta
	   Precondicion: mismas dimensiones (n_filas y n_columnas iguales en ambas)
	   Complejidad Temporal: O(n_filas*n_columnas)
	   Complejidad Espacial: O(n_filas*n_columnas)
	   O(n2)
*/

  Matriz operator-(const Matriz &otra) const;


/* Sobrecarga del operador producto por escalar. Multiplica la matriz por un número.
	   Parámetro: escalar
	   Retorno: matriz resultado
	   Precondicion: Ninguna
	   Complejidad Temporal: O(n_filas*n_columnas)
	   Complejidad Espacial: O(n_filas*n_columnas)
	   O(n2)
*/

  Matriz operator*(double escalar) const;


/* Sobrecarga del operador producto de matrices. Multiplica dos matrices.
	   Parámetro: matriz por la que se multiplica
	   Retorno: matriz resultado del producto
	   Precondicion: n_columnas (this) == n_filas (otra)
	   Complejidad Temporal: O(n_filas*this->n_columnas*otra.n_columnas)
	   Complejidad Espacial: O(n_filas*otra.n_columnas)
	   O(n3)
*/

  Matriz operator*(const Matriz &otra) const;


/* Calcula la matriz traspuesta.
	   Parámetro: Ninguno
	   Retorno: matriz traspuesta
	   Precondicion: Ninguna
	   Complejidad Temporal: O(n_filas*n_columnas)
	   Complejidad Espacial: O(n_filas*n_columnas)
	   O(n2)
*/

  Matriz calcularTraspuesta() const;


/* Indica si la matriz es simétrica.
	   Parámetro: Ninguno
	   Retorno: true si es simétrica, false en caso contrario
	   Precondicion: Ninguna
	   Complejidad Temporal: O(n_filas*n_columnas) (en cuadrada, se recorre aprox. media matriz)
	   Complejidad Espacial: O(1)
	   O(n2)
*/

  bool esSimetrica() const;


/* Obtiene el máximo de la matriz.
	   Parámetro: Ninguno
	   Retorno: valor máximo
	   Precondicion: la matriz no debe estar vacía (n_filas>0 y n_columnas>0)
	   Complejidad Temporal: O(n_filas*n_columnas)
	   Complejidad Espacial: O(1)
	   O(n2)
*/

  double obtenerMaximo() const;


/* Obtiene el mínimo de la matriz.
	   Parámetro: Ninguno
	   Retorno: valor mínimo
	   Precondicion: la matriz no debe estar vacía (n_filas>0 y n_columnas>0)
	   Complejidad Temporal: O(n_filas*n_columnas)
	   Complejidad Espacial: O(1)
	   O(n2)
*/

  double obtenerMinimo() const;


/*
* Parámetros:
*   - No recibe parámetros explícitos.
*   - Utiliza los atributos de la clase:
*
* Retorno:
*   - double: valor del determinante de la matriz.
*
* Precondiciones:
*   - La matriz debe ser cuadrada (n_filas == n_columnas).
*   - n_filas > 0 (la matriz no puede estar vacia).
*
* Complejidad Temporal:
*   - O(n!)
*   - Para una matriz de tamaño n:
*         det(n) = n * det(n-1)
*   - Lo que genera un crecimiento factorial:
*         n · (n-1) · (n-2) · ... · 1
*   - Por ello el tiempo crece muy rapidemante para matrices grandes.
*
* Complejidad Espacial:
*   - O(n) debido a la pila de llamadas recursivas.
*/

  double calcularDeterminante() const;


/* Realiza la asignación entre dos objetos de la clase Matriz. Crea una nueva matriz  con el resultado.
	   Parámetro: la matriz que se va a asignar
	   Retorno: una nueva matriz con la matriz pasada como parámetro.
	   Precondicion: Ninguno.
	   Complejidad Temporal: O(n_filas*n_columnas)
	   Complejidad Espacial: O(n_filas*n_columnas)
	   O(n2)
*/

  Matriz& operator= (const Matriz &m);


/* Permite rellenar todos los elementos de la matriz del objeto actual preguntando al usuario 
	   Parámetro: Ninguno
	   Retorno: Ninguno
	   Precondicion: La matriz no debe estar vacía
	   Complejidad Temporal: O(n_filas*n_columnas)
	   Complejidad Espacial: O(1)
	   O(n2)
*/
  

  void rellenarManual();


/* Permite rellenar todos los elementos de la matriz del objeto actual de forma aleatoria 
	   Parámetro: semilla que se utiliza para el generador aleatorio
	   Retorno: Ninguno
	   Precondicion: La matriz no debe estar vacía
	   Complejidad Temporal: O(n_filas*n_columnas)
	   Complejidad Espacial: O(1)
	   O(n2)

*/

  void rellenarAleatorio(long seed);



/* Imprime por pantalla todos los elementos de la matriz del objeto actual  
	   Parámetro: Ninguno
	   Retorno: Ninguno
	   Precondicion: La matriz no debe estar vacía
	   Complejidad Temporal: O(n_filas*n_columnas)
	   Complejidad Espacial: O(1)
	   O(n2)
*/

  void mostrarMatriz();


};

#endif // MATRIZ_H
