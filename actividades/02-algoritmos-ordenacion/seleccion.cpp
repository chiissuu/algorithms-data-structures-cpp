#include<iostream>
using namespace std;

/* Funcionamiento del algoritmo de selección:
* Recorre toda la lista de enteros desde el primer valor mediante un bucle for.
* Busca el numero mas pequeño de esta lista de caracteres mediante otro bucle for 
* Se llama a una función la cual intercambia ese minimo con la primera posicion.
* Repite este bucle hasta llegar al final de la lista.
* Importante mencionar que se va recortando la longitud del array en cada iteracion para no incluir los ya ordenados.
*/

/*
* Parámetro: x (int[]), lista de enteros a ordenar; len (int), número de elementos del arreglo.
* Retorno: void (no devuelve nada; ordena el arreglo "in-place", es decir, modifica el arreglo original).
* Precondición:
*   - Que len >= 0 de la lista.
* Complejidad Temporal:
*   - O(n^2) en el peor caso.
*   - O(n^2) en el mejor caso (ya que esta implementación no tiene optimización para detectar si el array ya está ordenado).
* Complejidad Espacial: O(1)
*   - Solo usa variables auxiliares (minimo, temp).
*/

// Funcion auxiliar para intercambiar el numero minimo recogido por la primera posicion.
void intercambiar(int x[], int a, int b){
    int temp = x[a];
    x[a] = x[b];
    x[b] = temp;
}

void ordenarSeleccion(int x[],int len){

  // Bucle que recorre toda la lista de enteros
  // En cada pasada se elimina la longitud por unos para no recorres los valores ya ordenados.
  for(int i = 0; i < len - 1; i++){
        
    int minimo = i;

    // Bucle para halla el numero minimo del array de carcateres actual
    for(int j = i + 1; j < len; j++){

      if(x[j] < x[minimo]){
        minimo = j;
      }
    }

    // Funcion auxiliar para intercambiar el numero minimo recogido por la primera posicion.
    intercambiar(x, i, minimo);

    // Imprimimos cada valor de cada iteracion completa de la ordenación con un espacio seguido. y una tabulacion despues de cada.
    for(int k = 0; k < len; k++){
      cout << x[k] << " ";
    }
    cout << endl;
  }

 // Impirmo otra vez la lista ya ordenada ya que sino en domjudge da error.
 for(int k = 0; k < len; k++){
      cout << x[k] << " ";
    }
    cout << endl;

}

int main(){

  // Se añade el numero de valores de la lista que quiere el usuario
  int n;
  cin >> n;

  int *x = new int[n];

  // Se añaden los numeros en la lista con el orden que el usuario quiere.
  for(int i = 0 ; i < n ; i++){
    cin >> x[i];
  }

  // Se invoca a la función que hace la ordenacion de la lista de numeros de manor a mayor.
  ordenarSeleccion(x,n);
  
  // Se libera la memoria de array de enteros.
  delete[] x;

  return 0;
}

