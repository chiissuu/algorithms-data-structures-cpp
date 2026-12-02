#include<iostream>
using namespace std;


/* Funcionamiento del Algoritmo de Raíces Cuadradas con Recursividad:

   El programa aproxima la raíz cuadrada de un número (num) mediante
   aproximaciones sucesivas.

   1) Se parte de un intervalo inicial [izq, der] = [0, num].
   2) En cada llamada se calcula el punto medio:
         medio = (izq + der) / 2
      y se imprime como aproximación.
   3) Se calcula el error como:
         diferencia = |medio^2 - num| (valor absoluto).
   4) Si diferencia < error, se detiene la recursión (aproximación válida).
   5) Si medio^2 > num, la raíz está a la izquierda => nuevo intervalo [izq, medio].
      Si medio^2 < num, la raíz está a la derecha  => nuevo intervalo [medio, der].

*/

/*
* Parámetros (función raizRec):
*   - num (double): número del que se quiere aproximar la raíz cuadrada.
*   - error (double): tolerancia máxima permitida (debe ser > 0).
*   - izq (double): límite inferior del intervalo de búsqueda.
*   - der (double): límite superior del intervalo de búsqueda.
*
* Retorno:
*   - void: imprime por consola cada aproximación (medio) hasta cumplir la tolerancia.
*
* Precondición:
*   - num >= 0
*   - error > 0
*   - izq y der definen un intervalo válido, con izq <= der
*   - En el programa, el intervalo inicial es [0, num].
*
* Complejidad Temporal:
*   - O(log((der - izq) / error)) en el peor caso, porque en cada llamada
*     se divide el intervalo a la mitad, por eso (log(n))
*   - O(1) en el mejor caso si la primera aproximación ya cumple diferencia < error.
*
* Complejidad Espacial:
*   - O(log((der - izq) / error)) debido a la pila de llamadas recursivas.
*/

void raizRec(double num, double error, double izq, double der) {
    double medio = (izq + der) / 2.0;
    double diferencia = medio * medio - num;
    if (diferencia < 0){
      diferencia = -diferencia;
    }

    cout << medio << endl;

    if (diferencia < error)
        return;

    if (medio * medio > num)
        raizRec(num, error, izq, medio);
    else
        raizRec(num, error, medio, der);
}

int main() {
    double num, error;

    cin >> num >> error;

    // Precondiciones
    if (num < 0 || error <= 0) {
        cout << "ERROR" << endl;
        return 0;
    }

    raizRec(num, error, 0, num);

    return 0;
}
