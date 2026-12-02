#include <string>

using namespace std;

class Agenda {
private:
    int capacidad;
    string* nombres;
    long* telefonos;
    bool* ocupados;

public:

    /* 1. Funcion Agenda(int capacidad)
     * Constructor de la agenda. Reserva memoria dinamica para los arrays
     * de nombres, telefonos y ocupados, e inicializa todas las posiciones
     * como vacias.
     * Retorno: no devuelve ningun valor.
     * Precondicion: assertdomjudge(capacidad > 0);
     * Complejidad temporal: O(capacidad), O(n)
     * Complejidad espacial: O(capacidad), O(n)
     */
    Agenda(int capacidad);

    /* 2. Funcion ~Agenda()
     * Destructor de la agenda. Libera la memoria dinamica reservada para
     * los arrays de nombres, telefonos y ocupados.
     * Retorno: no devuelve ningun valor.
     * Precondicion: ninguna.
     * Complejidad temporal: O(1)
     * Complejidad espacial: O(1)
     */
    ~Agenda();

    /* 3. Funcion obtenerPosicion(long telefono)
     * Calcula la posicion que corresponde a un telefono dentro de la tabla
     * hash usando el resto de la division entre el telefono y la capacidad.
     * Retorno: devuelve la posicion hash asociada al telefono.
     * Precondicion: ninguna.
     * Complejidad temporal: O(1)
     * Complejidad espacial: O(1)
     */
    int obtenerPosicion(long telefono);

    /* 4. Funcion existeContacto(long telefono)
     * Comprueba si el contacto con el telefono indicado esta almacenado en
     * la agenda.
     * Retorno: devuelve true si el contacto existe y false en caso contrario.
     * Precondicion: ninguna.
     * Complejidad temporal: O(1)
     * Complejidad espacial: O(1)
     */
    bool existeContacto(long telefono);

    /* 5. Funcion getContacto(long telefono)
     * Obtiene el nombre del contacto asociado al telefono indicado.
     * Retorno: devuelve el nombre del contacto.
     * Precondicion: assertdomjudge(existeContacto(telefono));
     * Complejidad temporal: O(1)
     * Complejidad espacial: O(1)
     */
    string getContacto(long telefono);

    /* 6. Funcion introducirContacto(long telefono, string contacto)
     * Inserta un nuevo contacto en la posicion correspondiente de la tabla
     * hash. Como esta agenda no gestiona colisiones, la posicion debe estar
     * libre.
     * Retorno: no devuelve ningun valor.
     * Precondicion: assertdomjudge(!ocupados[obtenerPosicion(telefono)]);
     * Complejidad temporal: O(1)
     * Complejidad espacial: O(1)
     */
    void introducirContacto(long telefono, string contacto);

    /* 7. Funcion eliminarContacto(long telefono)
     * Elimina el contacto con el telefono indicado marcando su posicion
     * como no ocupada.
     * Retorno: no devuelve ningun valor.
     * Precondicion: assertdomjudge(existeContacto(telefono));
     * Complejidad temporal: O(1)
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