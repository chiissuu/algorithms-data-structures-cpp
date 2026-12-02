#include<iostream>
using namespace std;


/* Funcionamiento del Algoritmo de Combinatoria:

   El programa calcula el número de combinaciones C(n, r)
   usando la fórmula matemática:

   C(n,r) = n! / (r! (n-r)!)

   Para ello se implementa una función recursiva que calcula
   el factorial de un número entero.

   El programa lee pares de valores (n, r) desde la entrada estándar.
   - Si n es negativo, el programa termina.
   - Si r < 0 o r > n, se imprime "ERROR".
   - En caso contrario, se calcula y muestra el valor de C(n,r).
*/


/*
* Parámetros:
*   - n (int): número total de elementos.
*   - r (int): número de elementos a seleccionar.
*
* Retorno:
*   - int: valor de la combinación C(n,r).
*
* Precondiciones:
*   - n >= 0
*   - r >= 0
*   - r <= n (porque factorial(n - r)
*
* Complejidad Temporal:
*   - La función factorial tiene complejidad O(n),
*     ya que se llama a la funcion n veces, actuando como la condicion de un for: i < n.
*
* Complejidad Espacial:
*   - O(n) debido a la reserva de memoria de la pila de llamadas recursivas
*     de la función factorial, EJ: factorial(5), factorial(4), factorial(3)...
*
*/

int factorial(int x) {

  if (x <= 1){ 
    return 1;          // 0! = 1 y 1! = 1
  }

  return (int)x * factorial(x - 1);

}

int main() {
  int n, r;

  while (cin >> n >> r) {

      if (n < 0){
        break;          // si n es negativo, termina el programa
      }

      // precondiciones: n >= 0, r >= 0, r <= n (porque factorial(n - r))
      if (r < 0 || r > n) {
        cout << "ERROR\n";
        continue;
      }

      int res = factorial(n) / (factorial(r) * factorial(n - r)); // C(n,r) = n! / (r! (n-r)!)
      cout << res << "\n";
  }

  return 0;
}

