#include <iostream>
using namespace std;

/* Nos piden utiliza Backtracking para este ejercicio.
* Este ejerciico a diferencia del ejercicio de la actividad 5 que hicimos del laberinto
* Teniamos 4 posibles movimiento, arriba, abajo, izquierda y derecha. En este vamos a tener los numeros del 1 al 9.
* Estos numeros del 1 al 9 se deben de sustituir por el comodin -1 para que la suma de los 4 numeros 
* introducidos por input sean la suma del ultimo input despues de la tabulacion.
*/

/* Para el desarollo de este algoritmo:
* Se me ocurre recorrer los 4 primeros inputs, si el numero no es -1, se pasa al siguiente.
* si es -1, se vana  aporbar todos los valores del 1 al 9 porbando la suma de los anteriores 
* hasta que la suma de el ultimo numero del input despues de la tabulacion ºn. Y se impirme esta suma final.
* Seva a utlizar la estructura de resolucon de backtracking utlizada en la actividad 5 de impirmir solucion, buscar solucion y main.
* El porgrama debe de estar preparado para cuando se pase mas de un -1 como se ve en los ejemplos.
* El porgrama tambien debe de estar preparado para enviar varios outpuets que son varias solucioens suma para el input.
*/

#define TAM 4 // define para definir que son como mucho 4 los numeros de la suma con los que se trabaja como aperce en el enunciado.


// 4 ImpirmirSolucion
// Se pasa como parametro el array solucion que contiene todas las posible soluciones suma al input dado
// y el tamaño de array de numeros numeros[] que tambien es el de salucion[] en este caso
void ImprimirSolucion(int solucion[], int tam) {

    // bucle for que como ya hemos encotrado uan solucion con el condificonal de la funcion BuscarSolucion
    // se va a impirmir esta solucion por pantalla valor a valor del array solucion.
    for (int i = 0; i < tam; i++) {
        cout << solucion[i];

        // Como vemos en ele ejemplo del outpur cada vez que se impirme un numeo de la solucion se deja un espacio
        if (i < tam - 1) { // para todas las pociones antes del 4 que se impirma un espacio despues.
            cout << " ";
        }
    }

    // Cuando se ha terminado con esta impresion se hace una tabulacion para esperar mas
    // impresiones tal y como se ve en el output de ejemplo 
    cout << endl;
}

//3 Funcion auxiliar sumar numeros a la que se le pasa como parametros la lista de numeros[]
// y el tamaño de este array de numeros que es 4 como indica el enunciado.
int SumarNumeros(int numeros[], int tam) {

    // se inicializa una variable suma 
    int suma = 0;

    // Bucle for qie suma los 4 nuermos del array y se guardan el la variable suma
    for (int i = 0; i < tam; i++) {
        suma = suma + numeros[i];
    }

    // Se devuelve la suma total.
    return suma;
}


// 2 BuscarSolucion
// Se convoca a esta funcion con los parametros: numeros[] que es la lusta de los 4 numeros con lo que se debe de porbar a hacer combinaciones que resulten en X 
// int posicion, la posicion con la que se va a analizar el numero actual.
// int solucion, array de todas las soluciones a la suma X de los 4 numeros de numeros[]
// int X, el numero resultado que debe de dar la suma de numeros[]
void BuscarSolucion(int numeros[], int posicion, int solucion[], int X) {

    // Caso base: si ya se han rellenado las cuatro posiciones se comprueba si la suma coincide con X.
    if (posicion == TAM) {

        // Se llama a la funcion auxiliar SumarNumeros que suma todos los numeros del array numeros[] actual
        // Y si la suma de estos da igual a el resultado esperado X se imprime esta solucion.
        // se imprime la solución encontrada.
        if (SumarNumeros(solucion, TAM) == X) {
            ImprimirSolucion(solucion, TAM);
        }

        // Sino, backtracking y se prueba otro numero.
        return;
    }

    // Si el número actual de posicion de numero[] no es comodín -1, se copia directamente
    // en la solución y se pasa a la siguiente posición.
    if (numeros[posicion] != -1) {
        solucion[posicion] = numeros[posicion];
        BuscarSolucion(numeros, posicion + 1, solucion, X);
    }

    // Si el número actual es -1, significa que es un comodín.
    // Se prueban todos los valores posibles entre 0 y 9 para esta posicion con un bucle for.
    else {
        for (int i = 0; i <= 9; i++) {

            // Se guarda el valor probado en la posición actual.
            solucion[posicion] = i;

            // Se llama recursivamente para continuar con la siguiente posición.
            // y ver si este valor actual de esta posicion congenia con las siguientes para el resultado final.
            BuscarSolucion(numeros, posicion + 1, solucion, X);

            // Backtracking: al volver de la llamada recursiva, se prueba otro valor para el comodín.
            // IMPORTANTE** No hace falta borrar solucion[posicion], porque se sobrescribirá.
        }
    }
}


// 1 Funcion principal main
int main() {

    // Array donde se van a guardan los cuatro numeros de entrada.
    int numeros[TAM];

    // Se leen primeros cuatro números que representan el input de la suma 
    for (int i = 0; i < TAM; i++) {
        cin >> numeros[i];
    }

    // Se lee el valor X que es el quinto input despues del \n
    // y es el valor que debe de sumar la conbinacion de sumas de los 4 numeros recogidoa anteriormente.
    int X; cin >> X;

    // Inicializamos el array donde se guardaran las posible soluciones a este problema.
    int solucion[TAM];

    // Se llama a la función de backtracking empezando desde el numero en la posición 0.
    BuscarSolucion(numeros, 0, solucion, X);

    return 0;
}