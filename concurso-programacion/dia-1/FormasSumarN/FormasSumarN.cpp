#include <iostream>
using namespace std;

/* Como nos dicen que calculemos todas las formas posicbles de un porblema
* Se sabe que este ejercicio va a utilizar el algoritmo de backtracking
*
* A difrenecia del que hicimos del laberinto, en el que se pobraban los movimineto arriba, abajo, derecha, izquierda.
* · En este vamos a probar los numeros del 1 al n-1
* En el del laberinto se marcaba una casilla X como viistada y en este 
* · vamos a añadir numeros que sean solucion a la solucion actualiza
* En el del laberinto si hay movimientos posible se desmarca y se vuleve atras
* · En este vamos a vover atras quitando ese numero.
* Funciones buscartesoro, impirmirlaberinto y el main. Se va a reutilizar lo que se peuda del codigo
* Hay que guardar los sumandos, que es el numero de numeros que tenemos acumulados en la suma
*  en cada vuelta del algoritmo de recursividad.
* el numero maximo de sumandos es N
*/


// 3Función ImpirmirSolución
//PAsamos por parametro el array dinamico objeto de numeros solucion y el
void ImprimirSolucion(int solucion[], int numSumandos){
    // Bucle for que recorre la lisya de los sumanods
    for (int i = 0; i < numSumandos; i++) {
        cout << solucion[i];

        // un espacio despues de cada numero de sumandos impreso.
        if (i < numSumandos - 1) {
            cout << " ";
        }
    }

    // tabulacion final
    cout << endl;
}


// 2Función Buscar solución
// Se pasa por parametro el numero que se quiere expresar como suma, la suma actual para la recursividad
// el array de los numeros sulucion para la suma y los sumanod guardados para la recurisvidad.
void BuscarSolucion(int n, int sumaActual, int solucion[], int numSumandos){

    // Si la suma actual es igual al numero que buscamos, se ha encontrado una solucion.
    // Se imprime la solucion y se vuelve al caso anterior, backtracking.
    if (sumaActual == n) {
        ImprimirSolucion(solucion, numSumandos);
        return;
    }

    // si la suma actual se pasa del numro buscado, esta rama de suma ya no es valida.
    // Por ello, volvemos al caso anterior, backtracking.
    if (sumaActual > n) {
        return;
    }

    // Si ya hemos usado n sumandos y no hemos llegado a n, no podemos seguir.
    // **El enunciado dice que el maximo numero de sumandos que se debe imprimir es N.
    if (numSumandos == n) {
        return;
    }

    // Se prueban todos los numeros posibles entre 1 y N - 1.
    for (int i = 1; i <= n - 1; i++) {

        // Se guarda el numero actual en la solucion temporal.
        solucion[numSumandos] = i;

        // Se llama recursivamente aumentando la suma actual
        // y pasando a la siguiente posicion de la solucion.
        BuscarSolucion(n, sumaActual + i, solucion, numSumandos + 1);
    }
}


// 1Función principal main.
int main() {

    // Se introduce el numero N que se quiere expresar como suma.
    int n; cin >> n;

    // Se crea un array dinamico para guardar temporalmente los sumandos de cada solucion.
    int *solucion = new int[n];

    // Se llama a la funcion de backtracking.
    // La suma empieza en 0 y al principio no hay ningun sumando guardado.
    BuscarSolucion(n, 0, solucion, 0);

    // Se borra el objeto de la lista dinamica como el anterior de la eurocopa.
    delete[] solucion;

    return 0;
}