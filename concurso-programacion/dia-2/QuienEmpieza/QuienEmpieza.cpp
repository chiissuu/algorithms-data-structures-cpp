#include <iostream>
#include <string> // se debe de utiliazr eata libreeria ya que ListaCircular.h/.cpp esta configurado para pasar en una funcion el valor en string
#include "ListaCircular.h"
#include "assertdomjudge.h"

using namespace std;


/* Para este ejercicio debemos de utilizar una lista circular, ya que los niños estan colocados en circulo
* y cuando se llega al final se sigue contando desde el principio. También dice que se van eliminando
* niños cada cierto numero de saltos, simulando el ejercicio de RuletaRusa.
* Por ello, voy a reutilizar parte del codigo del ejercicio RuletaRusa de la actividad7
* de esta asignatura, concretamente los archivos ListaCircular.cpp/.h , Nodo.h que viene con ello.
* y visualizar como funciona el main de RuletaRusa.cpp para ver como podria hacer este ejercicio.
*/

/* El input van a ser dos numeros el primero de ellos, N, es el numero de niños que juegan a este juego
* Y el output es el numero de niños que saltan antes de eliminar a uno.
* La entrada debe de termianr cuando se pasen por el input que los dos numeros sean 0.
* En un ejemplo que nos dan:  N:7 niños, se saltan S:2 antes de eliminar
*/ 

/* Debemos de etener en cuneta que en estos ejercicio de la ListaCircular, el
* elemento actual se represneta en la posicoon numero 0.
* En este ejercicio se gira la lista para colocar en la posocion 0 al niño que 
* debe de salir del circulo y en esa posicon ya se puede eliminar.
* Este proceso se repite hasta que queda un solo niño. 
*/

int main() {

    // Creamos las variables que perteneces al numero de niños y al numero de saltos antes de eliminar
    // Y recogemos estos valores.
    int N, S; cin >> N >> S;

    // La entrada termina cuando ambos valores son 0.
    while (N != 0 || S != 0) {

        // Comprobamos las precondiciones del problema, de N y S.
        assertdomjudge(N > 0 && N <= 10000);
        assertdomjudge(S >= 0 && S <= 1000);

        // Se crea la lista circular para representar a los niños colocados en círculo.
        ListaCircular chiquillos;

        // Se insertan en la lista circular los niños numerados desde 1 hasta N, el numero de niños pasado por entrada.
        for (int i = 1; i <= N; i++) {
            chiquillos.insertar(chiquillos.getN(), to_string(i)); // Aqui entra en juego el to_string, ya que ne la funcion que utilice
                                                  // en su momento requeria pasar un string como parametro.
                                                  // Como la variable i es un entero, se convierte a string
                                                  // para poder insertarla correctamente en la lista.        }
        }

        // Mientras quede mas de un niño en el círculo, como nso dicen en el enunciado, se siguen eliminando niños.
        while (chiquillos.getN() > 1) {

            // Se gira la lista para colocar en la posición 0 al niño que debe salir.
            // Si saltos = 2, se saltan dos niños.
            chiquillos.girar(S);

            // Siguiendo el ejemplo de los dos saltos, ahora el niño 3 tiene la posicon 0, que
            // en este caso se debe de eliminar.
            chiquillos.eliminar(0);
        }

        // Cuando solo queda un niño, ese es el que empezará buscando en el escondite.
        // Lo pasamos por pantalla y hacemos un \n para el siguiente caso de uso  si no es 0 0.
        cout << chiquillos.getValor(0) << endl;

        // Se elimina el último nodo para dejar la lista vacia nuevamnete para el nuevo caso de uso.
        chiquillos.eliminar(0);

        // Se lee el siguiente caso de uso.
        cin >> N >> S;
    }

    return 0;
}

