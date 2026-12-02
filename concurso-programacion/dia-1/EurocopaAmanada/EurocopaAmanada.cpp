#include<iostream>
using namespace std;

/* Este ejercicio usa divide y vencerás, igual que el ejercicio de la actividad 4
* MergeSort. En este algoritmo para este ejercicio:
* En el de Merge sort teniamos que divideir un array para ordenarlo 
* combianndo los numeros comparandolos.
* Y en este primero se divide el conjunto de equipos, y luego 
* se ordenan eligiendo al ganador segun si la ronda es par o impar.
* · ronda par, gana el de la la primra posocion, mitad izquierda
* · ronda impar, gana el de la segunda posicion, mitad derehca
* la ronda 0 es la final
*/

// Por ello voy a reutilizar su codigo con unas modificaciones para la funcion calcular_ganador
// el main ya se da entero peor lo comento para el entendimiento del ejercicio.


// Función de merge sort o divide y venceras modificada para este programa de equupos en vez de un array y con el condicional de quie n gana.
char calcular_ganador(char *equipos, int n, int ronda){
   
    // Caso base de la recursividad, si solo queda un equpi, ese es el ganador ya.
    if (n == 1) {
        return equipos[0];
    }

    // Se calcula la mitad de la lista de equipos.
    int mitad = n / 2;

    // Se calcula recursivamente el ganador de la mitad izquierda.
    char ganadorIzq = calcular_ganador(equipos, mitad, ronda + 1);

    // Se calcula recursivamente el ganador de la itad derecha.
    // equipos + mitad hace que se empiece a mirar desde la segunda mitad del array.
    char ganadorDer = calcular_ganador(equipos + mitad,mitad, ronda + 1);

    // Variable donde se guarda el ganador de la ronda actual.
    char ganador;

    // Condicional de quien gana segun el enunciado.
    if (ronda % 2 == 0) {
        ganador = ganadorIzq;  // Ronda par, gana el equipo de la la primra posocion, mitad izquierda  
    } else {
        ganador = ganadorDer; // Ronda impar, gana el equipo de la segunda posicion, mitad derehca
    }

    // Se imprime la ronda actual y el gandor del cruce.
    cout << "Ronda " << ronda << " Ganador " << ganador << endl;

    // Se devulve al ganador de esta ronda para la rescursividad.
    return ganador;
}

// Función principal main.
int main(){

    // Se introduce el numero de equipos.
    int n; cin >> n;

    // Se crea un array de caracterespara guardar los equipos 
    // como es de caracteres ponemos un +1 para el cafacter final nulo \0
    // No lo tiene en enunciado, pero si vemos un new 
    // debemos de poner un delete para liberar memoria
    char *equipos = new char[n+1];

    // Se rellena el array con letras empezando con la A al el numeo de equipos,
    // Por ejemplo si tenemos 4 equipos, pues añadira al array, A-0, B-1, C-2 y D-3
    for(int i = 0 ; i < n ; i++){

        equipos[i]='A'+i;

        equipos[n]=0;

    }

    
    // Aqui habia un error en el enunciado y es que al final del array de carcateres se añade el caracter nulo
    // y no un 0 como aparecua en el enunciado.         equipos[n]=0;
    equipos[n] = '\0';

    // Despues de tener todos los equipos en el array vamos a llamar a la funcion recursiva con este
    // array para que nos de el ganador utilizando el algoritmo del Merge sort o divide y venceras.
    // los parametros vana  ser los equipos, el nuemrod e equipos y la ronda 0 que es la final como dice el enunciado.
    calcular_ganador(equipos,n,0);

    // Como he dicho antes si hay un new siempre liberamos esa memoria del objeto.
    delete[] equipos;

}