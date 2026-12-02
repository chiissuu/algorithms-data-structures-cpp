#pragma once

#include "SolucionParcial.h" // Estructura que guarda el "x" e "y" de una soluci�n parcial

// Clase que representa una funci�n polin�mica de cualquier grado y de una variable independiente
class Polinomio{
 private:

 	int n; // Grado del polinomio. Tiene que ser >= 0

	float *coeficientes; // Array de coeficientes del polinomio (tamaño: n+1). 
						// Primero los coeficientes de los sumandos de grado menor.
	//Ej: p(x) = 6 - 5x + x²
	// coeficientes[0] = 6
	// coeficientes[1] = -5
	// coeficientes[2] = 1

	/* 1. Funcion obtenerAleatorioNormalEstandar()
	 * Descripcion: Genera un numero aleatorio que sigue una
	 * distribucion normal estandar, con media 0 y desviacion tipica 1, usando
	 * la suma de 12 valores aleatorios uniformes entre 0 y 1 y restando 6.
	 * Retorno: devuelve un numero float aleatorio.
	 * Precondicion: el generador aleatorio debe haber sido inicializado con srand.
	 * Complejidad temporal: O(1).
	 * Complejidad espacial: O(1).
	 */
	float obtenerAleatorioNormalEstandar();

	/* 2. Funcion obtenerRaizRecursivo(SolucionParcial solucionParcialInicial)
	 * Descripcion: Implementa la parte recursiva del algoritmo genetico. A partir
	 * de una solucion parcial padre, genera 10 hijos mutados, evalua el polinomio
	 * en cada hijo y selecciona el mejor. Si el mejor hijo mejora al padre, continua
	 * recursivamente; en caso contrario, termina la busqueda.
	 * Retorno: devuelve el valor x de la raiz aproximada encontrada.
	 * Precondicion: solucionParcialInicial debe tener correctamente inicializados los valores x e y.
	 * Complejidad temporal: O(g * n), siendo g el numero de generaciones realizadas
	 * y n el grado del polinomio.
	 * Complejidad espacial: O(g), debido a las llamadas recursivas.
	 */
	float obtenerRaizRecursivo(SolucionParcial solucionParcialInicial);

public:

	/* 3. Funcion Polinomio(int n, float *coeficientes)
	 * Descripcion: Constructor de la clase Polinomio. Inicializa el grado del
	 * polinomio y copia en memoria propia los coeficientes recibidos.
	 * Retorno: no devuelve ningun valor.
	 * Precondicion: n >= 0 y coeficientes != NULL.
	 * Complejidad temporal: O(n), siendo n el grado del polinomio.
	 * Complejidad espacial: O(n), por la reserva del array interno de coeficientes.
	 */
	Polinomio(int n, float *coeficientes);


	/* 4. Funcion evaluar(float x)
	 * Descripcion: Evalua el polinomio en el valor x recibido como parametro.
	 * Recorre el array de coeficientes y calcula la suma de cada coeficiente por
	 * la potencia correspondiente de x.
	 * Retorno: devuelve p(x), es decir, el valor del polinomio para la x indicada.
	 * Precondicion: el polinomio debe haber sido construido correctamente.
	 * Complejidad temporal: O(n), siendo n el grado del polinomio.
	 * Complejidad espacial: O(1).
	 */
	float evaluar (float x);

	/* 5. Funcion obtenerRaiz()
	 * Descripcion: Inicia la busqueda de una raiz aproximada del polinomio mediante
	 * un algoritmo genetico. Crea la solucion parcial inicial con x = 0 y llama al
	 * metodo recursivo encargado de generar mutaciones.
	 * Retorno: devuelve el valor x de la raiz aproximada encontrada.
	 * Precondicion: el polinomio debe estar correctamente inicializado.
	 * Complejidad temporal: O(g * n), siendo g el numero de generaciones realizadas
	 * y n el grado del polinomio.
	 * Complejidad espacial: O(g), por la recursividad del algoritmo.
	 */
	float obtenerRaiz();

	/* 6. Funcion ~Polinomio()
	 * Descripcion: Destructor de la clase Polinomio. Libera la memoria dinamica
	 * reservada para almacenar los coeficientes del polinomio.
	 * Retorno: no devuelve ningun valor.
	 * Precondicion: ninguna.
	 * Complejidad temporal: O(1).
	 * Complejidad espacial: O(1).
	 */
	~Polinomio();
};

