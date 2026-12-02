#include<iostream>
#define TAM 10
using namespace std;


/* Explicación de la función (void imprimirLaberinto(char** laberinto){}):
*
* Esta función recorre la matriz que representa el laberinto y muestra por
* pantalla su contenido completo, imprimiendo una fila en cada línea.
*
* ----- Parámetros, precondiciones, retorno, temporal y espacial ----
*
* Parámetros:
* - char** laberinto: matriz dinámica de caracteres de tamaño estatico 10 * 10, TAM * TAM
*
* Precondiciones:
* - la matriz debe estar correctamente inicializada antes de llamar a la función.
*
* Retorno:
* - la función no devuelve ningún valor, void, solo muestra el estado actual de laberinto[][]
*
* Complejidad temporal:
* - La complejidad temporal es n^2 (ya que recorre el array dimensiinal una vez) si nos basamos en TAM. Si nos basamos en que
* - las dimensiones de este pprgrama estan estaticas en 10, seria O(1). Pero como hay una definicion de TAM, 
* - asumo que se referira a esa.
*
* Complejidad espacial:
* - O(1), ya que no utiliza memoria auxiliar.
*/

void imprimirLaberinto(char** laberinto){
  for(int i=0 ; i < TAM ; i++){ 
    for(int j = 0 ; j < TAM ; j++)
      cout << laberinto[i][j];
      cout << endl; // cada vez que se ha impreso una fila del laberinto se pasa a la siguiente.
    }
}

/* Explicación de la función buscarTesoro (bool buscarTesoro(char** laberinto, int x, int y, int& sol_x, int& sol_y){}):
*
* Esta función busca recursivamente un camino desde la posición actual (x, y)
* hasta la casilla que contiene el tesoro 'T', utilizando la técnica de
* backtracking. Para ello, comprueba si la posición actual es válida, evita
* paredes (*) y casillas ya visitadas(X), marcando el camino temporalmente con 'X' y
* explora las cuatro direcciones posibles en el orden indicado por el enunciado:
* arriba, derecha, abajo e izquierda. Se empieza desde 0,0.
*
* Si encuentra el tesoro, guarda sus coordenadas en sol_x y sol_y y devuelve
* true. Si desde una casilla no se puede llegar al tesoro, deshace la marca
* realizada y devuelve false, retrocediendo así al estado anterior.
*
* ----- Parámetros, precondiciones, retorno, y complejidad temporal y espacial ----
*
* Parámetros:
* - char** laberinto: matriz de dos dimensiones dinámica de caracteres de tamaño TAM x TAM.
* - int x: fila actual en la que se encuentra la búsqueda.
* - int y: columna actual en la que se encuentra la búsqueda.
* - int& sol_x: referencia donde se almacenará la fila del tesoro si se encuentra.
* - int& sol_y: referencia donde se almacenará la columna del tesoro si se encuentra.
*
* Precondiciones:
* - laberinto debe apuntar a una matriz válida de tamaño TAM x TAM.
* - x e y representan la posición actual desde la que se intenta continuar la búsqueda.
* - el laberinto debe estar correctamente inicializado con caracteres válidos
*   ('.', '*', 'T' y eventualmente 'X' durante la exploración).
*
* Retorno:
* - true si existe un camino desde la posición (x, y) hasta el tesoro.
* - false si no existe un camino válido desde esa posición.
*
* Complejidad temporal:
* - En el pero caso del problema que es el que analizamos en clase, tenemos en cuenta que 
*   desde cada posición del array TAM * TAM pueden explorarse hasta 4 movimientos.
*   Por ello la complejidad temporal O(4^(TAM*TAM)).
*
* Complejidad espacial:
* - O(TAM*TAM) en el peor caso, ya que se puede llamar a todas las casillas en la recursividad.
*/

// Pasamos como parametro el laberinto, la x y la y de la solucion del tesoro con direcciones de memoria
// para actualizarlas del main. Ya que si lo pasamos sin parametros estamos haciendo una copia y no se actualizara el valor.

bool buscarTesoro(char** laberinto, int x, int y, int& sol_x, int& sol_y) {
    
    // Fuera de límites, que este en que x o y esten en posciones negativas o mayores a 10., volvemos al caso
    //anterior, backtracking con false.
    if (x < 0 || x >= TAM || y < 0 || y >= TAM) {
        return false;
    }

    // Pared (*) o ya visitada (X), volvemos al caso anterior con false, backtracking
    if (laberinto[x][y] == '*' || laberinto[x][y] == 'X') {
        return false;
    }

    // Tesoro encontrado (T), actualizamos las cordenadas de solución, y true, salimos de la recurisvidad.
    if (laberinto[x][y] == 'T') {
        sol_x = x;
        sol_y = y;
        return true;
    }

    // Solo podemos continuar por celdas libres, si no se ha llegado al tesoro y no hay camino libre,  
    // backtracking, colvemos hacia atras y probamos otros movimientos llegando a nuevos caminos.
    if (laberinto[x][y] != '.') {
        return false;
    }

    // Marcar camino
    laberinto[x][y] = 'X';

    // Orden: Arriba, Derecha, Abajo, Izquierda

    // Arriba: x - 1, y
    if (buscarTesoro(laberinto, x - 1, y, sol_x, sol_y)){
      return true;
    }

    // Derecha: x, y + 1
    if (buscarTesoro(laberinto, x, y + 1, sol_x, sol_y)){ 
      return true;
    }

    // Abajo: x + 1, y
    if (buscarTesoro(laberinto, x + 1, y, sol_x, sol_y)){
      return true;
    }

    // Izquierda: x, y - 1
    if (buscarTesoro(laberinto, x, y - 1, sol_x, sol_y)){
      return true;
    }

    // Backtracking: si no se ha cumplido ninguna de las condiciones anteriores, volvemos al caso anterior
    // y volvemos a probar el movimiento a otra posicion. Si ninguna de estas funciona para ninguna de las coordenadas,
    // se devuelve false en el primer caso  de la recursividad y por ende es inalcalzable.
    laberinto[x][y] = '.';
    return false;
}


int main(){

  // Creamos las variables de filas y columnas aqui ya que las vamos a utlilzar para crear la memoria del laberinto,
  // darle valores y por ultimo borrarla. Utilizando estas variables auxiliares en varias partes del codigo.
  int i,j;

  // Variables del main para almacenar las cordenadas del tesoro.
  int sol_x = 0, sol_y = 0;

  // Se crea una matriz dinamica de dos dimensiones laberinto[fila][columna]
  char **laberinto;

  // Reservamos primero memoria para las filas 
  laberinto = new char*[TAM];

  // Y ahora para las columnas 
  for(i = 0 ; i < TAM ; i++){
    laberinto[i] = new char[TAM];

    // Y aprovechamos y rellenamos el laberinto con lo que se pase por entrada. Asi no tenemos que hacer otro bucle anidado.
    for(j = 0 ; j < TAM ; j++){
      cin >> laberinto[i][j];
    }
  }

  // Le pasamos como parametros el laberinto, donde empieza, que como dice el enunciado es en x=0 y=0 
  // y las direcciones de memoria de la solucion para que se modifiquen en el main para el output.

  // Si la funcion buscar tesoro tiene como retorno true, se imprime el laberinto modificado y un mensaje
  // de encontrado con las cordenadas del tesoro.
  if (buscarTesoro(laberinto, 0, 0, sol_x, sol_y)){
    imprimirLaberinto(laberinto);
    cout << "ENCONTRADO " << sol_x << " " << sol_y << endl;
  } else {
    cout << "INALCANZABLE" << endl;
  }

  // Por ultimo, no hay que olvidarse de en un array de dos dimensiones debemos borrar la memoria ya que sino hay una figa de memoria.
  // Primero vamos a borrar el contenido de cada fila
  for (i = 0; i < TAM; i++) {
        delete[] laberinto[i];
  }

  // Y luego las columnas vacias
  delete[] laberinto;

  return 0;
}

