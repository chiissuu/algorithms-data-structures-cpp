#include "Polinomio.h"
#include <cstring>
#include <cassert> // Utilizo esta libreria para las precondiciones ya que ya venia en la plantilla
				  // investigando es lo mismo que assertdomjudge
#include <cstdlib>
#include <cmath>
#include <iostream>

using namespace std;


/* Descripcion general del programa:
 * Este programa calcula una aproximacion a una raiz de un polinomio usando
 * un algoritmo genetico. 
 *
 * El polinomio se representa mediante su grado y un array de coeficientes, 
 * donde la posicion i contiene el coeficiente del termino de grado i. 
 * Para buscar la raiz, se parte de una solucion inicial
 * x = 0 y se generan, en cada generacion, 10 hijos mediante mutaciones aleatorias
 * con distribucion normal estandar. Se selecciona el hijo cuyo valor absoluto
 * de p(x) sea menor. Si ese hijo mejora al padre, continua la busqueda
 * recursivamente; si no mejora, se devuelve la x del padre como raiz aproximada.
 */


// 1. float Polinomio::obtenerAleatorioNormalEstandar
float Polinomio::obtenerAleatorioNormalEstandar() {

	// Una variable aleatoria normal est�ndar se puede calcular o bien con "normal_distribution" de la biblioteca "random" (versi�n 2011 de C++)
	// o bien mediante 12 sumas sucesivas de valores aleatorios uniformes entre 0 y 1 (nos lo da rand()/(float)RAND_MAX),
	// y luego rest�ndole 6. M�s detalles sobre este m�todo en 
	// http://en.wikipedia.org/wiki/Normal_distribution#Generating_values_from_normal_distribution
	// Para calcular una normal no est�ndar recordemos que ser�a X = media + desviaci�n*Z, donde Z es la normal est�ndar

	float suma=0; // Suma de 12 variables aleatorias uniformes entre 0 y 1

	for (int i=0; i<12; i++){ 
		suma = suma + rand()/(float)RAND_MAX;
	}

	return(suma-6);	
}

// 2. float Polinomio::obtenerRaizRecursivo
float Polinomio::obtenerRaizRecursivo(SolucionParcial padre) {

	// Imprimimos el padre
    cout<<"Seleccionada"<<endl;
	padre.imprimir();
	cout<<"Mutaciones"<<endl;
	
	// Calculamos la mutaci�n para cada hijo (10)  y evaluamos el polinomio para dicha mutaci�n
	// Imprimimos la solucion parcial encontrada para las mutaciones (hijo.imprimir()
	// Elegimos el mejor hijo de numeroHijo.
	
	SolucionParcial mejorHijo;
	bool existeMejorHijo = false;

	float mejorValor = fabs(padre.y);

	for (int i = 0; i < 10; i++) {
		SolucionParcial hijo;

		hijo.x = padre.x + obtenerAleatorioNormalEstandar();
		hijo.y = evaluar(hijo.x);

		hijo.imprimir();

		if (fabs(hijo.y) < mejorValor) {
			mejorValor = fabs(hijo.y);
			mejorHijo = hijo;
			existeMejorHijo = true;
		}
	}

	// Si el mejor hijo es mejor que el padre, hacemos que tenga descendencia. Si no, hemos acabado
	if (existeMejorHijo) {
		return obtenerRaizRecursivo(mejorHijo);
	}

	return padre.x;
	
}

// 3. Polinomio::Polinomio
Polinomio::Polinomio(int n, float *coeficientes) {

	// Precondicion: n >= 0 y coeficientes != NULL
	assert(n >= 0);
	assert(coeficientes != NULL);

	// Guarda el grado recibido y crea una copia propia del array de coeficientes.
	this->n = n;
	this->coeficientes = new float[n + 1];

	for (int i = 0; i <= n; i++) {
		this->coeficientes[i] = coeficientes[i];
	}

}

//  4. float Polinomio::evaluar
float Polinomio::evaluar(float x) {

	float resultado = 0; // Empieza por 0 porque aqui se ira acumulando el valor final del polinomio 

	// El bucle recorre todos los coeficientes, desde el termino de grado 0
	// hasta el termino de grado n.
	// En cada vuelta suma al resultado el coeficiente correspondiente
	// multiplicado por la potencia de x que le corresponde.	
   for (int i = 0; i <= n; i++) {
        resultado = resultado + coeficientes[i] * pow(x, i);
	}

	return resultado;

}

//   5. float Polinomio::obtenerRaiz
float Polinomio::obtenerRaiz() {

	// Creamos la solucion parcial inicial del algoritmo genetico.
	// Se crea una variable de tipo SolucionParcial, (SolucionParcial.h) que 
	// guarda los datos x e y.
	SolucionParcial inicial;

	// Se pone la x incial a 0 como indica el enunciado.
	// Y luego se calcula cuanto vale el polinomio en esa x, inicial.y = p(0).
	inicial.x = 0;
	inicial.y = evaluar(inicial.x);

	// Iniciamos la busqueda recursiva de la raiz a partir de esa solucion inicial.
	return obtenerRaizRecursivo(inicial);

}

//  6. Polinomio::~Polinomio
Polinomio::~Polinomio() {

	// Libera la memoria dinamica reservada para el array interno de coeficientes.
	delete[] coeficientes;
	coeficientes = NULL;

}
