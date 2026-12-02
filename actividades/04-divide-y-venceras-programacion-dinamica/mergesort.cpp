#include <iostream>
using namespace std;


/* Función combinar dos arrays numericos, (void combinar(int a[], int len_a, int b[], int len_b, int c[]))
 * Combina dos arrays ya ordenados, a y b, en un tercer array c,
 * también ordenado de menor a mayor.
 *
 * Parámetros:
 *   - a[]: primer array ordenado
 *   - len_a: longitud de a
 *   - b[]: segundo array ordenado
 *   - len_b: longitud de b
 *   - c[]: array resultado, con tamaño len_a + len_b
 *
 * Precondiciones:
 *   - a está ordenado de menor a mayor
 *   - b está ordenado de menor a mayor
 *   - c tiene espacio suficiente para len_a + len_b elementos
 *
 * Complejidad temporal:
 *   - O(len_a + len_b), porque cada elemento se recorre una sola vez.
 *   - O(n), un bucle while que recorre los elemenots una vez.
 *
 * Complejidad espacial:
 *   - O(len_a + len_b), O(n), ya que se recorrem todos los elementos
 *   - de nuevo para reservar memoria en el array c que tiene la logitud del array a y b.
 */
 

void combinar(int a[], int len_a, int b[], int len_b, int c[]){
  int i = 0; // +indice de a
  int j = 0; // índice de b
  int k = 0; // índice de c

  // Mientras que los iteradores de a y b sean menores que la longitud
  // Se va a comprar el primer indice del array a y b. El que sea menor se copaiara en c
  // Ordenando de esta forma los arrayas a y b en un array resultado c.
  while (i < len_a && j < len_b) {
       if (a[i] <= b[j]) {
          c[k] = a[i];
          i++;
        } else {
           c[k] = b[j];
          j++;
       }
       k++;
   }

    while (i < len_a) {
        c[k] = a[i];
        i++;
        k++;
    }

    while (j < len_b) {
        c[k] = b[j];
        j++;
        k++;
    }
}


/* Función para ordenar un array numerico por merge sort, (void ordenarMergeSort(int x[], int len))
 * El algoritmo:
 *   1. Divide el array en dos mitades.
 *   2. Ordena recursivamente cada mitad.
 *   3. Combina ambas mitades ordenadas en un array temporal.
 *   4. Copia el resultado al array original.
 * Además, tras cada combinación, imprime el contenido parcial ordenado
 *
 * Parámetros:
 *   - x[]: array a ordenar
 *   - len: número de elementos del array
 *
 * Precondiciones:
 *   - x es un array válido de tamaño len
 *   - len >= 0
 *
 * Complejidad temporal:
 *   - O(len * log (len)), O(n * log (n))Se recorren todos los elementos del array multiplicado por el
 *   - numero de veces que se divide entre dos por el merge sort.
 *
 * Complejidad espacial:
 *   - O(len), O(n), por los arrays temporales que se utilizan en cada instante.
 */


void ordenarMergeSort(int x[], int len)
{
    if (len <= 1) // caso basico, si es una lista de un numero ya esta ordenado
        return;
    else {

        // Se alamacena la mitad de la longitud
        // SI es impar, se divide el array en dos partes de tamaños dfirentes: ej len = 5, der 2 izq 3
        int mitadlen = len / 2;

        // Crear y copiar las dos mitades
        int* izq = new int[mitadlen];
        int* der = new int[len - mitadlen];

        for (int i = 0; i < mitadlen; i++) {
            izq[i] = x[i];
        }

        for (int i = mitadlen; i < len; i++) {
            der[i - mitadlen] = x[i];
        }

        // Ordenar dos mitades
        ordenarMergeSort(izq, mitadlen);
        ordenarMergeSort(der, len - mitadlen); // Hay que poner len - mitadlen por si el caso es impar

        // Combinar ambas mitades y guardarlo en una variable temporal
        int* temp = new int[len];
        combinar(izq, mitadlen, der, len - mitadlen, temp);

        // Copiar del array temporal al array resultado e impirmir el proceso como se pide
        for (int k = 0; k < len; k++) {
            x[k] = temp[k];
            cout << x[k] << " ";
        }
        cout << endl;

        // Eliminamos la memoria de los arrays temporales
        delete[] izq;
        delete[] der;
        delete[] temp;
    }
}


int main() {

  // Se recoge cada numero y se alamacena en el array numerico x[]
    int n;
    cin >> n;

    int* x = new int[n];

    for (int i = 0; i < n; i++) {
        cin >> x[i];
    }

    // Se llama al algoritmo de ordenación
    ordenarMergeSort(x, n);

    delete[] x; // Se elimina la memoria guardada en el array numerico x[]
    return 0;
}

