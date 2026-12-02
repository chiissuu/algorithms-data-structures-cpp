#include<iostream>
using namespace std;


/* Algoritmo de Burbuja:
* Algoritmo de ordenación que recorre repetidamente el array
* comparando cada elemento con el siguiente.
*
* Si un elemento es mayor que el que está a su derecha,
* se intercambian sus posiciones.
*
* Este proceso se repite varias veces hasta que no queden
* elementos desordenados y toda la lista quede ordenada
* de menor a mayor.
*/

/*
* Parámetro: x (int[]), lista de enteros a ordenar; len (int), número de elementos del arreglo.
* Retorno: void, devuelve por consola el estado de la lista en cada iteración,modificando el arreglo original.
* Precondición:
*   - Que len >= 0 de la lista.
* Complejidad Temporal:
*   - O(n^2) en el peor caso.
*   - O(n^2) en el mejor caso (ya que esta implementación no tiene optimización para detectar si el array ya está ordenado).
* Complejidad Espacial: O(1)
*   - Solo usa una variable auxiliar (aux).
*/


void ordenarBurbuja(int x[],int len)
{

  // Recorre toda la lista de numeros.
  for(int i = 1; i < len ; i++){

    // Recorre el siguiente numero de la lista para comparar. 
    for(int j = 0; j < len - 1; j++){

      // Si el numero actual es mayor que el siguiente,
      if(x[j] > x[j + 1]){

        // Se hace un intercambio del numero siguiente con el actual.
        int aux = x[j];
        x[j] = x[j + 1];
        x[j + 1] = aux;
      }

    }      

      // Imprimimos cada valor de cada iteracion completa de la ordenación con un espacio seguido.
    for(int k=0;k<len;k++){
	      cout<<x[k]<<" ";
      }
      cout << endl;
    }  
}


int main(){

  // Se añade el numero de valores de la lista que quiere el usuario
  int n;
  cin>>n;

  int *x = new int[n];

  // Se añaden los numeros en la lista con el orden que el usuario quiere.
  for(int i = 0 ; i < n ; i++){
    cin >> x[i];
  }

  // Se invoca a la función que hace la ordenacion de la lista de numeros de manor a mayor.
  ordenarBurbuja(x,n);
  
  // Se libera la memoria de array de enteros.
  delete[] x;

  return 0;
  
}
