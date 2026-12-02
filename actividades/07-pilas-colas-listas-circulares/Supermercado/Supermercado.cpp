#include "Supermercado.h"
#include "assertdomjudge.h"

/* 1. Funcion Supermercado(int n)
 * Constructor del supermercado. Reserva memoria para n cajas e inicializa
 * cada posicion del array con una cola vacia.
 * Retorno: no devuelve ningun valor.
 * Precondicion: assertdomjudge(n > 0);
 * Complejidad temporal: O(n)
 * Complejidad espacial: O(n)
 */
Supermercado::Supermercado(int n){

  // Comprobamos que el numero de cajas sea valido.
  assertdomjudge(n > 0);

  // Guardamos el numero de cajas del supermercado.
  n_cajas = n;

  // Reservamos memoria para un array de n cajas.
  cajas = new Cola[n_cajas];
}

/* 2. Funcion nuevoUsuario(int n, int id)
 * Encola un nuevo usuario con identificador id en la caja n.
 * Retorno: no devuelve ningun valor.
 * Precondicion: assertdomjudge(n >= 0 && n < n_cajas);
 * Complejidad temporal: O(1)
 * Complejidad espacial: O(1)
 */
void Supermercado::nuevoUsuario(int n, int id){

  // Comprobamos que la caja indicada exista.
  assertdomjudge(n >= 0 && n < n_cajas);

  // Insertamos al usuario en la cola correspondiente a la caja n.
  cajas[n].encolar(id);
}

/* 3. Funcion cerrarCaja(int n)
 * Simula el cierre de la caja n repartiendo sus usuarios de forma equitativa
 * entre el resto de cajas, recorriendolas de 0 a n_cajas-1 e introduciendo
 * un usuario en cada caja distinta de la que se cierra.
 * Retorno: no devuelve ningun valor.
 * Precondicion: assertdomjudge(n >= 0 && n < n_cajas); assertdomjudge(!cajas[n].estaVacia());
 * Complejidad temporal: O(k * n_cajas), siendo k el numero de usuarios de la caja n.
 * Complejidad espacial: O(1)
 */
void Supermercado::cerrarCaja(int n){

  // Que la caja exista y que no este vacia
  assertdomjudge(n >= 0 && n < n_cajas);
  assertdomjudge(!cajas[n].estaVacia());

  // Mientras queden usuarios en la caja que se quiere cerrar
  // vamos recorriendo todas las cajas para repartirlos
  while(!cajas[n].estaVacia()){

    // Recorremos las cajas de izquierda a derecha.
    for(int i = 0; i < n_cajas && !cajas[n].estaVacia(); i++){

      // No podemos mover usuarios a la misma caja que se esta cerrando.
      if(i != n){

        // Sacamos un usuario de la caja que se cierra
        int usuario = cajas[n].desencolar();

        // Lo metemos en la caja actual del recorrido.
        cajas[i].encolar(usuario);
      }
    }
  }
}

/* 4. Funcion atenderUsuario(int n)
 * Atiende al primer usuario de la caja n, eliminandolo de la cola y
 * devolviendo su identificador.
 * Retorno: entero con el id del usuario atendido.
 * Precondicion: assertdomjudge(n >= 0 && n < n_cajas); assertdomjudge(!cajas[n].estaVacia());
 * Complejidad temporal: O(1)
 * Complejidad espacial: O(1)
 */
int Supermercado::atenderUsuario(int n){

  // Que la caja exista y que tenga usuarios.
  assertdomjudge(n >= 0 && n < n_cajas);
  assertdomjudge(!cajas[n].estaVacia());

  // Atendemos al primer usuario de la cola de esa caja.
  return cajas[n].desencolar();
}

/* 5. Funcion cajaVacia(int n)
 * Indica si la caja n esta vacia o no.
 * Retorno: true si la caja esta vacia, false en caso contrario.
 * Precondicion: assertdomjudge(n >= 0 && n < n_cajas);
 * Complejidad temporal: O(1)
 * Complejidad espacial: O(1)
 */
bool Supermercado::cajaVacia(int n){

  // Comprobamos que la caja indicada exista.
  assertdomjudge(n >= 0 && n < n_cajas);

  // Devolvemos si la cola de esa caja esta vacia.
  return cajas[n].estaVacia();
}

