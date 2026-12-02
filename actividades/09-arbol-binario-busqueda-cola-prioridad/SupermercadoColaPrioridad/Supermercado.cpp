#include "Supermercado.h"
#include "assertdomjudge.h"

// En el fichero Supermercado.h viene todas las explicaciones generales de las funciones, su retornos
// parametros, y complejidades tenporales y espaciales.
// En este fichero Supermercado.cpp viene el codigo de esas funciones y se explican las lineas de ellas que creo necesarias,
// que sean conceptos nuevos o robustos.


// 1. Funcion Supermercado(int n)
Supermercado::Supermercado(int n){

  // Se comprueba que el numero de cajas del supermercado sea mayor que 0.
  assertdomjudge(n > 0);

  // Se guarda en el atributo n_cajas el numero total de cajas que tendra el supermercado.
  n_cajas = n;

  // Se reserva memoria dinamica para crear un array de n_cajas colas con prioridad,
  // donde cada posicion del array representa una caja del supermercado.
  cajas = new ColaPrioridad[n_cajas];
}

// 2. Funcion nuevoUsuario(int n, int id)
void Supermercado::nuevoUsuario(int n, int id){

  // Se comprueba que la caja indicada existe, es decir, que su posicion este
  // entre 0 y n_cajas - 1.
  assertdomjudge(n >= 0 && n < n_cajas);

  // Se inserta el usuario con identificador id en la caja n.
  // Como cada caja es una cola con prioridad, el usuario se colocara
  // en la posicion que le corresponda dentro del monticulo.
  cajas[n].encolar(id);
}

// 3. Funcion cerrarCaja(int n)
void Supermercado::cerrarCaja(int n){

  // Se comprueba que la caja que se quiere cerrar existe.
  assertdomjudge(n >= 0 && n < n_cajas);

  // Se comprueba que la caja a cerrar no este vacia.
  assertdomjudge(!cajas[n].estaVacia());

  // Comprobamos que exista al menos una caja distinta de n y no vacia
  // para poder repartir los usuarios.
  bool hayDestino = false;

  // Recorremos todas las cajas del supermercado buscando una caja destino valida.
  for(int i = 0; i < n_cajas; i++){

    // La caja destino debe ser distinta de la que se cierra y ademas no estar vacia.
    if(i != n && !cajas[i].estaVacia()){
      hayDestino = true;
    }
  }

  // Si no existe ninguna caja destino valida, el programa da error.
  assertdomjudge(hayDestino);

  // Mientras queden usuarios en la caja que se cierra, se van repartiendo
  // de uno en uno entre las cajas no vacias.
  while(!cajas[n].estaVacia()){

    // Se recorren las cajas de 0 a n_cajas - 1 para repartir equitativamente.
    for(int i = 0; i < n_cajas && !cajas[n].estaVacia(); i++){

      // Solo se puede mover un usuario a una caja distinta de la que se cierra
      // y que ademas no este vacia.
      if(i != n && !cajas[i].estaVacia()){

        // Se saca de la caja que se cierra el usuario que llego antes,
        // ya que desencolar en una cola con prioridad devuelve el menor id.
        int usuario = cajas[n].desencolar();

        // Ese usuario se introduce en la caja destino actual del recorrido.
        cajas[i].encolar(usuario);
      }
    }
  }
}

// 4. Funcion atenderUsuario(int n)
int Supermercado::atenderUsuario(int n){

  // Se comprueba que la caja indicada existe.
  assertdomjudge(n >= 0 && n < n_cajas);

  // Se comprueba que esa caja no este vacia.
  assertdomjudge(!cajas[n].estaVacia());

  // Se atiende al usuario con mayor prioridad de la caja n,
  // es decir, al que tiene el menor id.
  return cajas[n].desencolar();
}

// 5. Funcion cajaVacia(int n)
bool Supermercado::cajaVacia(int n){

  // Se comprueba que la caja indicada existe.
  assertdomjudge(n >= 0 && n < n_cajas);

  // Devuelve true si la caja no tiene usuarios y false en caso contrario.
  return cajas[n].estaVacia();
}

