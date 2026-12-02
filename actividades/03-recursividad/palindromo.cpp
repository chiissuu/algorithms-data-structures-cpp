#include<iostream>
#include <cstring>   // para strlen, ver el ultimo inidce de la cadena.
using namespace std;


/* Funcionamiento del Algoritmo del Palíndromo Recursivo:

  El algoritmo compara el primer carácter con el último.
  - Si son distintos, la cadena no es palíndromo y devuelve 0.
  - Si son iguales, se realiza una llamada recursiva reduciendo
    el rango de comparación (inicio + 1, fin - 1).
  - El caso base ocurre cuando los índices se cruzan o coinciden,
    lo que significa que la cadena es palíndromo y devuelve 1.
*/


/*
* Parámetros:
*   - cad (char[]): cadena de caracteres que contiene la palabra.
*   - inicio (int): índice inicial de la comparación.
*   - fin (int): índice final de la comparación.
*
* Retorno:
*   - int:
*       1 si la cadena es palíndromo.
*       0 si no lo es.
*
* Precondición:
*   - La longitud de la cadena debe ser <= n (n = 20)
*   - La lista de caracteres debe estar correctamente terminado en '\0'.
*   - inicio >= 0
*   - fin >= 0
*   - inicio <= fin inicialmente.
*
* Complejidad Temporal:
*   - O(n), ya que se llama a la funcion recursiva i < n veces.
*     Donde n es el numero de veces que se compara inicio con fin.
*
* Complejidad Espacial:
*   - O(n) debido a la pila de llamadas recursivas.
*/


int esPalindromo(char cad[], int inicio, int fin) {
    // Caso base
    if (inicio >= fin)
        return 1;

    // Si los caracteres no coinciden
    if (cad[inicio] != cad[fin])
        return 0;

    // Llamada recursiva
    return esPalindromo(cad, inicio + 1, fin - 1);
}

int main() {
    char palabra[21];   // 20 caracteres + '\0'

    cin >> palabra;

    int longitud = strlen(palabra);

    cout << esPalindromo(palabra, 0, longitud - 1) << endl;

    return 0;
}

