#include <iostream>
#include "ListaContigua.h"

using namespace std;

/* Algoritmo Voraz:
* El algoritmo voraz consiste en tomar en cada paso la mejor decisión posible
* EN el ejercicio se nos pide recoger todos los datos de la entrada, los casos el n de pila y su voltaje
* ordenar las pials de menor a mayir
* si la suma de la pila mas pequeña con la mas grande de su voltaje es mayor a o igual a v se puede formar un coche
* si no llega la pila mas pequeñla no peude formar pareja,  ni con la mas grande entonces se descarta.
* Por ello vamos a necesitar ve tor y por ello he decidido meter ListaContigua.cpp/.h de actividades anteriores
* Y como también hay que ordenar el resultado del algoritmo he escogido el de insercion.
*/

// He reutilizado el codigo de el algoritmo de insercion de la actividad 2
// Y listaContigua de la actividad 6 moficando lo que no es necesario pars el ejercicio.

// Función para ordenar la listaContigua mediantye el algoritmo de insercion.
void ordenarInsercion(ListaContigua &lista) {

    // usamos la funcion getn para obtener la longitud de la listaContigua
    int len = lista.getN();

    // 
    for (int i = 1; i < len; i++) {
        int key = lista.getValor(i);
        int j = i - 1;

        while (j >= 0 && lista.getValor(j) > key) {
            lista.setValor(j + 1, lista.getValor(j));
            j--;
        }

        lista.setValor(j + 1, key);
    }
}

int main() {

    // Creamos una variable para el n de casos que es lo pirmeor que se pasa y lo recogemos
    int casos; cin >> casos;

    // Mientras que los casos sena mayores a 0, se analizara cada caso.
    while (casos > 0) {

        // N, numero de pilas que tiene cada caso. segudnas entradas
        // V, voltake minimo que necesita un coche para funcionar. terceras entradas del programa
        int N; int V; cin >> N >> V;

        // Se crea la lista de pilas, el numero de pilas de este caso
        ListaContigua pilas(N);

        // lee la cuerta entrada que son los voltajes para cada N
        for (int i = 0; i < N; i++) {
            int voltaje;
            cin >> voltaje;

            // Y los inserta segun el valor de esa n
            pilas.insertar(pilas.getN(), voltaje);
        }

        // Se ordena la pila con el algoritmo de insercion
        ordenarInsercion(pilas);

        // Se crean tres punteros 
        int izquierda = 0; // apunta a la pila mas pequeña
        int derecha = pilas.getN() - 1; // apunta a la pila mas grande 
        int coches = 0; // es la varibale que va a contra cuantos coches se peuden poner en funcionamineto

        // Mientras que haya al menos dos pilas disponibles
        while (izquierda < derecha) {

            //se suma la pila mas pequeña a la mas grande 
            int suma = pilas.getValor(izquierda) + pilas.getValor(derecha);

            // De esta forma vemos que si la suma es mayor o igual al voltaje
            // el coche se puede poner en funcionamineto
            if (suma >= V) {
                coches++;
                izquierda++;
                derecha--;
            } else {
                izquierda++; // se descarta solo a la pila pequeña ya que 
                            // la pila más grande era la mejor opción posible. Si ni con esa llega, tampoco llegará con pilas más pequeñas.
            }
        }

        // Impirmimos el resultado final que muestra el numero de coches que se pueden poner en funcionamineto
        cout << coches << endl;

        casos --; // Se resta un caso porque ya se ha resuelto.
    }

    return 0;
}

