#include <iostream>
using namespace std;


/* Explicación del programa:
* Lo que se hace es construir previamente la tabla del triángulo de Pascal
* hasta MAX_N. Cada posición tabla[n][r] almacena el número combinatorio C(n,r).
* De esta forma, cuando el usuario introduce n y r, el resultado se obtiene
* directamente consultando la tabla, sin necesidad de volver a calcularlo.
*/


/* Explicación de la generacion del triangulo de Pascal (void construirPascal(){}):
* ----------------------------------------------------------------------
 * Se contruye el triángulo de Pascal hasta el nivel MAX_N (10 según el enunciado)
 * utilizando programación dinámica.
 *
 * La idea de la programación dinámica es resolver un problema grande
 * reutilizando soluciones de subproblemas más pequeños previamente calculados.
 *
 * En este caso se construye una tabla donde cada posición tabla[n][r]
 * representa el valor de la combinación C(n,r).
 *
 * Para calcular cada valor se usa la formula del triángulo de Pascal:
 *
 *      C(n,r) = C(n-1,r-1) + C(n-1,r)
 *
 * Cada elemento del triángulo se obtiene sumando dos valores de la fila anterior.
 *
 * Se establecen los casos base:
 *
 *      C(n,0) = 1
 *      C(n,n) = 1
 *
 * Estos valores corresponden a los bordes del triángulo de Pascal.
 *
 * A partir de ahí, el algoritmo rellena la tabla fila por fila.
 * Cuando se calcula una posición tabla[n][r], los valores necesarios
 * (tabla[n-1][r-1] y tabla[n-1][r]) ya han sido calculados previamente.
 *
 * De esta forma se evita recalcular combinaciones repetidas y
 * posteriormente cualquier combinación C(n,r) se puede obtener
 * consultando directamente la tabla.
 *
 * ----------------------------------------------------------------------
 * Precondiciones:
 *   - MAX_N >= 0
 *
 * Complejidad temporal:
 *   - O(MAX_N^2), dos for que se inicializan en 0. O(n^2)
 *
 * Complejidad espacial:
 *   - O(MAX_N^2), se reserva memoria para cada elemento del los dos for's.
 */


const int MAX_N = 10;
int tabla[MAX_N + 1][MAX_N + 1]; // Arrays empiezan desde el 0, por eso +1

void construirPascal() {
    for (int n = 0; n <= MAX_N; n++) {
        for (int r = 0; r <= n; r++) {
            if (r == 0 || r == n) {
                tabla[n][r] = 1;
            } else {
                tabla[n][r] = tabla[n - 1][r - 1] + tabla[n - 1][r];
            }
        }
    }
}


/* Explicacion finalmente de la funcion combinación (asumo que es necesario el análisis)[int combinacion(int n, int r)]
 * Devuelve el valor C(n, r) consultando directamente la tabla
 * del triángulo de Pascal ya construida anteriormente.
 *
 * Precondiciones:
 *   - n > 0
 *   - n < MAX_N
 *   - r > 0
 *   - r < n
 *
 * Complejidad temporal:
 *   - O(1), ya que se accede a la tabla directamente, no hay bucles.
 *
 * Complejidad espacial:
 *   - O(1), no usa memoria.
 */


int combinacion(int n, int r) {
    return tabla[n][r];
}


int main() {
    int n, r;

    construirPascal();

    while (cin >> n >> r) {

      // Precondiciones
      // SI n es menor que 0 se sale del porgrama
        if (n < 0) {
            break;
        }

      // Si n es mayor al numero maximo de entradas del numero de pasacal o
      // r es menor a 0 o
      // r en mayor a n, se imprime error.
        if (n > MAX_N || r < 0 || r > n) {
            cout << "ERROR\n";
            continue; // Slata el siguiente ciclo del while
        }

        cout << combinacion(n, r) << "\n";
    }

    return 0;
}

