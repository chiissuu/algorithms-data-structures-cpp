#include <string>
#include "ListaEnlazada.h"

using namespace std;

class Agenda {
private:
    int capacidad;
    int n;
    ListaEnlazada *tabla;

public:

    /* 1. Funcion Agenda(int capacidad)
     * Constructor de la agenda. Reserva memoria dinamica para un vector de
     * capacidad listas enlazadas e inicializa el numero de elementos a 0.
     * Retorno: no devuelve ningun valor.
     * Precondicion: assertdomjudge(capacidad > 0);
     * Complejidad temporal: O(capacidad), O(n)
     * Complejidad espacial: O(capacidad), O(n)
     */
    Agenda(int capacidad);

    /* 2. Funcion ~Agenda()
     * Destructor de la agenda. Libera la memoria dinamica reservada para
     * toda la tabla hash.
     * Retorno: no devuelve ningun valor.
     * Precondicion: ninguna.
     * Complejidad temporal: O(capacidad), O(n)
     * Complejidad espacial: O(1)
     */
    ~Agenda();

    /* 3. Funcion obtenerPosicion(long telefono)
     * Calcula la posicion hash asociada al telefono usando el resto de la
     * division entre el telefono y la capacidad.
     * Retorno: devuelve la posicion de la tabla hash que corresponde al telefono.
     * Precondicion: ninguna.
     * Complejidad temporal: O(1)
     * Complejidad espacial: O(1)
     */
    int obtenerPosicion(long telefono);

    /* 4. Funcion existeContacto(long telefono)
     * Comprueba si el contacto con el telefono indicado esta almacenado en la
     * lista enlazada de la posicion hash correspondiente.
     * Retorno: devuelve true si el contacto existe y false en caso contrario.
     * Precondicion: ninguna.
     * Complejidad temporal: O(n)
     * Complejidad espacial: O(1)
     */
    bool existeContacto(long telefono);

    /* 5. Funcion getContacto(long telefono)
     * Devuelve el nombre del contacto asociado al telefono indicado.
     * Retorno: devuelve el nombre del contacto.
     * Precondicion: assertdomjudge(existeContacto(telefono));
     * Complejidad temporal: O(n)
     * Complejidad espacial: O(1)
     */
    string getContacto(long telefono);

    /* 6. Funcion introducirContacto(long telefono, string contacto)
     * Inserta un nuevo contacto en la lista enlazada de la posicion hash
     * correspondiente.
     * Retorno: no devuelve ningun valor.
     * Precondicion: assertdomjudge(!existeContacto(telefono));
     * Complejidad temporal: O(n)
     * Complejidad espacial: O(1)
     */
    void introducirContacto(long telefono, string contacto);

    /* 7. Funcion eliminarContacto(long telefono)
     * Elimina el contacto con el telefono indicado de la lista enlazada de
     * la posicion hash correspondiente.
     * Retorno: no devuelve ningun valor.
     * Precondicion: assertdomjudge(existeContacto(telefono));
     * Complejidad temporal: O(n)
     * Complejidad espacial: O(1)
     */
    void eliminarContacto(long telefono);

    /* 8. Funcion imprimir()
     * Muestra por pantalla el contenido completo de la tabla hash.
     * Retorno: no devuelve ningun valor.
     * Precondicion: ninguna.
     * Complejidad temporal: O(capacidad), O(n)
     * Complejidad espacial: O(1)
     */
    void imprimir();
};

