#include"ColaPrioridad.h"

class Supermercado
{
private:

  ColaPrioridad *cajas; // Puntero al array dinamico que almacena todas las cajas del supermercado.

  int n_cajas; // numero de cajas total que tiene el supermercado

public:

  /* 1. Funcion Supermercado(int n)
  * Descripcion: Constructor del supermercado. Reserva memoria dinamica para
  * almacenar n cajas e inicializa el numero de cajas.
  * Retorno: no devuelve ningun valor.
  * Precondicion: assertdomjudge(n > 0);
  * Complejidad temporal: O(n)
  * Complejidad espacial: O(n)
  */
  Supermercado(int n);

  /* 2. Funcion nuevoUsuario(int n, int id)
  * Descripcion: Inserta un nuevo usuario con identificador id en la caja n.
  * Retorno: no devuelve ningun valor.
  * Precondicion: assertdomjudge(n >= 0 && n < n_cajas);
  * Complejidad temporal: O(log k), k el numero de usuarios de la caja n.
  * Complejidad espacial: O(1)
  */
  void nuevoUsuario(int n,int id);  

  /* 3. Funcion cerrarCaja(int n)
  * Descripcion: Cierra la caja n repartiendo sus usuarios entre las restantes
  * cajas no vacias, recorriendolas de 0 a n_cajas-1 e introduciendo un unico
  * usuario en cada una antes de volver a empezar.
  * Retorno: no devuelve ningun valor.
  * Precondicion: assertdomjudge(n >= 0 && n < n_cajas); assertdomjudge(!cajas[n].estaVacia());
  * Complejidad temporal: O(k * n_cajas * log m), siendo k el numero de usuarios de la caja n y m el numero de usuarios de una caja destino.
  * porque para repartir los k usuarios se recorren las cajas del supermercado y cada insercion/extraccion en una cola con prioridad cuesta O(log m).
  * Complejidad espacial: O(1)
  */
  void cerrarCaja(int n);  

  /* 4. Funcion atenderUsuario(int n)
  * Descripcion: Atiende al usuario que esta al frente de la caja n, eliminandolo
  * de su cola de prioridad y devolviendo su identificador.
  * Retorno: entero con el id del usuario atendido.
  * Precondicion: assertdomjudge(n >= 0 && n < n_cajas); assertdomjudge(!cajas[n].estaVacia());
  * Complejidad temporal: O(log k), k el numero de usuarios de la caja n.
  * Complejidad espacial: O(1)
  */
  int atenderUsuario(int n);

  /* 5. Funcion cajaVacia(int n)
  * Descripcion: Indica si la caja n esta vacia o no.
  * Retorno: true si la caja no tiene usuarios, false en caso contrario.
  * Precondicion: assertdomjudge(n >= 0 && n < n_cajas);
  * Complejidad temporal: O(1)
  * Complejidad espacial: O(1)
  */
  bool cajaVacia(int n);
};

