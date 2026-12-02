#include <iostream>
using namespace std;


/* Función delvolverCambio(int n)
 *
 * Esta vez para la explicacion de la función he decidido hacerla linea por línea dentro de la función
 *
 * Precondicion:
 *   - n < 0,
 *
 * Complejidad temporal:
 *   - O(1), Es curisoo porque esta vez no es n aunque haya un bucle for ya que 
 *     La entrada ya esta predefinida y no es una entrada n que no se sabe. 
 *     Se ve en el (i < 8) por eso es O(1), si fuera (i < n) seria O(n).
 *
 * Complejidad espacial:
 *   - O(1), porque solo se usan variables auxiliares y el array es de tamaño fijo (8).
 *
 */


string devolverCambio(int n) { // en c++ string con minuscula sino da error no como en java 

    // Se crea un array de numeros estatico para los difrenties tipos de peseta
    int monedas[] = {500, 200, 100, 50, 25, 10, 5, 1};

    // El resultado va a ser un array que concatene cada cantidad de moneda en orden de la lista monedas[]
    string resultado = "";

    // Bucle for que recorre todas la lista del tipo monedas
    for (int i = 0; i < 8; i++) {

        // Como es una division entre enteros (int) se va a despreciar los decimales
        int num = n / monedas[i];

        // Se convierte el numero de momnedas de ese tipo que se caben en las restantes y se convierten a textp
        resultado += to_string(num);

        // COmo indica el PDF, cada numero tiene un espacio y por ello antes de llegar al ultimo i <  7debebmos añadir un espacio " " entre cada numero
        if (i < 7) {
            resultado += " ";
        }

        // Mediante % sacamos el resto de la division y se actualiza n para el siguiente loop de bucle.
        n = n % monedas[i];
    }

    // Devolviendo el string final 
    return resultado;
}


int main() {

    // Se pasa los numeros continuamente a traves del while
    int n;

    while (cin >> n) {

      // Precondicion para n
      // SI n es menor que 0 se sale del porgrama
        if (n < 0) {
            break;
        }

        cout << devolverCambio(n) << "\n";
    }

    return 0;
}

