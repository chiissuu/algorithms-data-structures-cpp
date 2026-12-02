#include <string>

using namespace std;

class Agenda {
private:
    int capacidad;
    int n;
    string* nombres;
    long* telefonos;
    bool* vacias;
    bool* borradas;

public:

    /* 1. Funcion Agenda(int capacidad)
     * Constructor de la agenda. Reserva memoria dinamica para los arrays
     * de nombres, telefonos, vacias y borradas, inicializa el numero de
     * elementos a 0 y marca todas las posiciones como vacias y no borradas.
     * Retorno: no devuelve ningun valor.
     * Precondicion: assertdomjudge(capacidad > 0);
     * Complejidad temporal: O(capacidad), O(n)
     * Complejidad espacial: O(capacidad), O(n)
     */
    Agenda(int capacidad);

    /* 2. Funcion ~Agenda()
     * Destructor de la agenda. Libera la memoria dinamica reservada para
     * todos los arrays de la tabla hash.
     * Retorno: no devuelve ningun valor.
     * Precondicion: ninguna.
     * Complejidad temporal: O(1)
     * Complejidad espacial: O(1)
     */
    ~Agenda();

    /* 3. Funcion obtenerPosicion(long telefono)
     * Calcula la posicion hash inicial asociada al telefono usando el resto
     * de la division entre el telefono y la capacidad.
     * Retorno: devuelve la posicion hash inicial del telefono.
     * Precondicion: ninguna.
     * Complejidad temporal: O(1)
     * Complejidad espacial: O(1)
     */
    int obtenerPosicion(long telefono);

    /* 4. Funcion buscarContacto(long telefono)
     * Busca la posicion real en la que esta almacenado un contacto. Empieza
     * en la posicion hash inicial y recorre secuencialmente la tabla mientras
     * no encuentre una posicion vacia no borrada o el telefono buscado.
     * Retorno: devuelve la posicion real del contacto o -1 si no existe.
     * Precondicion: ninguna.
     * Complejidad temporal: O(capacidad), O(n)
     * Complejidad espacial: O(1)
     */
    int buscarContacto(long telefono);

    /* 5. Funcion buscarHueco(long telefono)
     * Busca una posicion valida para insertar un nuevo contacto. Empieza en
     * la posicion hash inicial y realiza exploracion lineal hasta encontrar
     * una casilla vacia o borrada.
     * Retorno: devuelve la posicion donde insertar el contacto.
     * Precondicion: assertdomjudge(!isLlena());
     * Complejidad temporal: O(capacidad), O(n)
     * Complejidad espacial: O(1)
     */
    int buscarHueco(long telefono);

    /* 6. Funcion isLlena()
     * Comprueba si la tabla hash ha alcanzado su maxima capacidad.
     * Retorno: devuelve true si la tabla esta llena y false en caso contrario.
     * Precondicion: ninguna.
     * Complejidad temporal: O(1)
     * Complejidad espacial: O(1)
     */
    bool isLlena();

    /* 7. Funcion existeContacto(long telefono)
     * Comprueba si el contacto con el telefono indicado esta almacenado en
     * la agenda, aunque no se encuentre en su posicion hash inicial.
     * Retorno: devuelve true si el contacto existe y false en caso contrario.
     * Precondicion: ninguna.
     * Complejidad temporal: O(capacidad), O(n)
     * Complejidad espacial: O(1)
     */
    bool existeContacto(long telefono);

    /* 8. Funcion getContacto(long telefono)
     * Obtiene el nombre del contacto asociado al telefono indicado.
     * Retorno: devuelve el nombre del contacto.
     * Precondicion: assertdomjudge(existeContacto(telefono));
     * Complejidad temporal: O(capacidad), O(n)
     * Complejidad espacial: O(1)
     */
    string getContacto(long telefono);

    /* 9. Funcion introducirContacto(long telefono, string contacto)
     * Inserta un nuevo contacto en la tabla hash. Si la posicion hash inicial
     * esta ocupada, busca otra posicion libre mediante exploracion lineal.
     * Retorno: no devuelve ningun valor.
     * Precondicion: assertdomjudge(!isLlena() && !existeContacto(telefono));
     * Complejidad temporal: O(capacidad), O(n)
     * Complejidad espacial: O(1)
     */
    void introducirContacto(long telefono, string contacto);

    /* 10. Funcion eliminarContacto(long telefono)
     * Elimina el contacto con el telefono indicado marcando su posicion como
     * borrada para no romper la exploracion lineal de la tabla hash.
     * Retorno: no devuelve ningun valor.
     * Precondicion: assertdomjudge(existeContacto(telefono));
     * Complejidad temporal: O(capacidad), O(n)
     * Complejidad espacial: O(1)
     */
    void eliminarContacto(long telefono);

    /* 11. Funcion imprimir()
     * Muestra por pantalla el contenido completo de la tabla hash.
     * Retorno: no devuelve ningun valor.
     * Precondicion: ninguna.
     * Complejidad temporal: O(capacidad), O(n)
     * Complejidad espacial: O(1)
     */
    void imprimir();
};

