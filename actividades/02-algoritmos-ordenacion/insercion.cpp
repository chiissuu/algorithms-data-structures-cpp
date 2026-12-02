#include<iostream>
using namespace std;


/* Algoritmo de Inserción:
* Algoritmo de ordenación que recorre el array desde la segunda posición
* tomando cada elemento y comparándolo con los anteriores.
* Si el elemento es menor que los anteriores, estos se desplazan
* una posición hacia la derecha hasta encontrar la posición correcta.
* El elemento se inserta entonces en su lugar correspondiente.
*
* El proceso se repite hasta que todos los elementos del array
* quedan ordenados de menor a mayor.
*/

/*
* Parámetro: x (int[]), lista/arreglo de enteros a ordenar; len (int), número de elementos del arreglo.
* Retorno: void, devuelve por consola la lista ordenada, modificando la lista original.
* Precondición:
*   - Que len >= 0 de la lista.
* Complejidad Temporal: 
*   - O(n^2) en el peor caso.
*   - Mejor caso: O(n) si el array ya está ordenado.
* Complejidad Espacial: O(1)
*   - Solo usa variables auxiliares (key, j, i, k).
*/

void ordenarInsercion(int x[], int len){

    // Bucle que recorre toda la lista, en Wikipedia pone que se emepieza en 2 pero en C++ es a 1.
    // Se empieza en el 1 porque ya esta ordenado.
    for(int i = 1; i < len; i++){  
        
        // Se guarda el numero a insertar en su posicon correcta.
        int key = x[i];            

        // Se empieza a comparar con el numero anterior
        int j = i - 1;             
        
        // Mientras que no salgamos de la lista y el numero anterior es mayor al guardado.
        while(j >= 0 && x[j] > key){

          // Se despalza el numero hacia la derecha y se sigue revisando hacia la izq.
            x[j + 1] = x[j];       
            j = j - 1;             
        }
        
        // Cuando se sale del bucle while, se inserta el numeor guardado en su posicion correcta.
        x[j + 1] = key;           

        // Imprimimos cada valor de cada iteracion completa de la ordenación con un espacio seguido.
        for(int k = 0; k < len; k++){
            cout << x[k] << " ";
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
  ordenarInsercion(x,n);
  
  // Se libera la memoria de array de enteros.
  delete[] x;

  return 0;
}


