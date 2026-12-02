#include "Matriz.h"
#include <iostream>
#include <math.h>
#include <stdlib.h>

// Cuando haya precondiciones poner esta funcion en vez de assert por el programa de correción.
#define assertdomjudge(x) if(!(x)){std::cout<<"ERROR"<<std::endl;exit(0);} 

/* 1 · Contructor por defecto:
* Matriz sin elementos,
* nfilas y ncolumnas a 0 y el puntero de la matriz a NULL.
*/

Matriz::Matriz(){

    this->n_filas = 0;
    this->n_columnas = 0;

    matriz = NULL;
}

/* 2 · Contructor con dos parametros de la matriz:
* Precondocionales de que los parametros deben ser mayor a o igual a 0.
* Reservamos los espacios de la matriz en funcion de los parametros nfilas y ncolumnas
*/

Matriz::Matriz(int n_filas, int n_columnas){

  // Precondicionales
  assertdomjudge(n_filas >= 0);
  assertdomjudge(n_columnas >= 0);

  this->n_filas = n_filas;
  this->n_columnas = n_columnas;

  // Aunque exista el contructor sin parametros, si se le pasa a este constructor los valores, 0,0 se le asigan como NULL a la matriz como en el de sin parametros.
  if (n_filas == 0 || n_columnas == 0) {
      matriz = NULL;
  } else {
    // Reservar filas
    matriz = new double*[n_filas];

    // Reservar columnas para cada fila
    for (int i = 0; i < n_filas; i++) {
        matriz[i] = new double[n_columnas];
    }
  } 

}

/* 3 · Contructor copia:
* Contructor al que se le pasa por parametro una matriz. con cont no modificamos la original y con & tenemos un puntero para trabajar con ella. 
* Copiaremos los parametros de la pasada por parametro y crearemos una nueva identica.
* Hay que comporbar tambien si la matriz es nula 0x0 para asugarle el valor NULL directammnete. 
* No se incluyen precondiciones assetdomjudge ya que la matriz pasada por parametro es valida.
*/ 

Matriz::Matriz(const Matriz &otra) {

    // Copiar dimensiones
    n_filas = otra.n_filas;
    n_columnas = otra.n_columnas;

    // Si la matriz está vacía
    if (n_filas == 0 || n_columnas == 0) {
        matriz = NULL;
    } else {

        // Reservar memoria
        // para las filas
        matriz = new double*[n_filas];

        // para las columnas de cada fila
        for (int i = 0; i < n_filas; i++) {
            matriz[i] = new double[n_columnas];
        }

        // Copiar elementos
        for (int i = 0; i < n_filas; i++) {
            for (int j = 0; j < n_columnas; j++) {
                matriz[i][j] = otra.matriz[i][j];
            }
        }
    }
}


/* 4 · Destructor
* Destructor que libera toda la memoria creada apartir de los news.
*/ 

Matriz::~Matriz(){

  // Si la matriz no esta vacia, se libera la memoria.
  if (matriz != NULL) {
    // Borra cada fila de la matriz
    for (int i = 0; i < n_filas; i++) {
            delete[] matriz[i];
        }

    // Borra el array de punteros
    delete[] matriz;

    }
}

/* 5 · Operador suma y resta
* Funciones que van a sumar dos matrices y devolver la matriz resultado de su operacion correspondiente.
* Existe una precondicion que es que para que la operacion suma y resta sean validades deben de tener las mismas dimenesiones
*/ 

// El const al final de la funcion significa que la funcion actual no modifica a  el objeto actual, solo opera con el.
Matriz Matriz::operator+(const Matriz &otra) const {

    // Precondicion, si el numero de filas y de columnas no es el mismo en ambas funciones no es valido.
    assertdomjudge(n_filas == otra.n_filas);
    assertdomjudge(n_columnas == otra.n_columnas);

    // Creamos una nueva matriz resultado con los mismos valores ya validos de this.
    Matriz res(n_filas, n_columnas);

    // Se recorren todos los valores de las matrices y se suma añadiendo los valores a la matriz resultado.
    for (int i = 0; i < n_filas; i++) {
        for (int j = 0; j < n_columnas; j++) {
            res.matriz[i][j] = matriz[i][j] + otra.matriz[i][j];
        }
    }

    // Devuelve la matriz resultado.
    return res;
}

// No lo explico ya que es lo mismo que la suma pero con el operador resta.
Matriz Matriz::operator-(const Matriz &otra) const {
    assertdomjudge(n_filas == otra.n_filas);
    assertdomjudge(n_columnas == otra.n_columnas);

    Matriz res(n_filas, n_columnas);

    for (int i = 0; i < n_filas; i++) {
        for (int j = 0; j < n_columnas; j++) {
            res.matriz[i][j] = matriz[i][j] - otra.matriz[i][j];
        }
    }
    return res;
}


/* 6 · Operador producto por escalar :
* Función que sirve para multiplicar una matriz por un numero escalar pasado por parametro.
*/ 

Matriz Matriz::operator*(double escalar) const {

    // Se crea la matriz resultado mediante los valores this ya que tendra las msimas dimensiones que la original.
    Matriz res(n_filas, n_columnas);

    // Bucle for que recorre toda la matriz multiplicando cada elemento por el escalar pasado por parametro
    for (int i = 0; i < n_filas; i++) {
        for (int j = 0; j < n_columnas; j++) {
            res.matriz[i][j] = matriz[i][j] * escalar;
        }
    }

    // Se devuelve la matriz resultado.
    return res;
}


/* 7 · Operador producto por una matriz  
* Función producto que multiplica la matriz actual por una pasada por parametro.
*/ 

Matriz Matriz::operator*(const Matriz &otra) const {

    // Precondicion para la multiplicacion de dos matrices, para que esto sea valido
    // el numero de columnas de la primera matriz debe ser igual al numero de filas de la segunda.
    assertdomjudge(n_columnas == otra.n_filas);

    // Se crea la matriz resultado mediante los valores this ya que tendra las msimas dimensiones que la original.
    Matriz res(n_filas, otra.n_columnas);

    // Bucle for que recorre toda la matriz multiplicando cada elemento de la pirmera matriz por el de la segunda y guardandolo en la mtriz resultado.
      // Se recorren las filas de la primera matriz, i
    for (int i = 0; i < n_filas; i++) {
      // Se recorten las columnas de la segunda matriz, j
        for (int j = 0; j < otra.n_columnas; j++) {

            res.matriz[i][j] = 0;  // importante inicializar ya que se vana a acomular valores con el +=

            // Se realiza la suma de productos, k
            for (int k = 0; k < n_columnas; k++) {
                res.matriz[i][j] += matriz[i][k] * otra.matriz[k][j];
            }
        }
    }

    // Se devuelve la matriz resultado.
    return res;
}

/* 8 · Matriz calcularTraspuesta()  
* Función que cambia la matriz de orden inverso, siendo esta su traspuesta.
* Para ello se cambian los valores de [i][j] a [j][i]
*/ 

Matriz Matriz::calcularTraspuesta() const {

  // Creamos la matriz resultado con las dimensiones invertidas de la matriz original.
  Matriz res(n_columnas, n_filas);

  // Bucle que recorre todos los elementos de la matriz y para la matriz resultado cambia los elementos actuales de orden.
  for (int i = 0; i < n_filas; i++) {
    for (int j = 0; j < n_columnas; j++) {
       res.matriz[j][i] = matriz[i][j];
    }
  }

  // Retornamos la matriz resultado
  return res;

}


/* 9 · bool esSimetrica()  
* Funcion si que devulve true si la matriz es simetrica y false si no lo es por bool.
* Una función es simetrica siempre y cuando [i][j] = [j][i] para todas las posiciones, osea si los elementos que guardan una posicion simetrica respecto de la diagonal principal son iguales.
* n_filas != n_columnas no es una precondicion.
*/ 
bool Matriz::esSimetrica() const {
  
    // Si no es cuadrada, no puede ser simétrica
    if (n_filas != n_columnas)
        return false;

    // Bucle que recorre toda la matriz
    for (int i = 0; i < n_filas; i++) {
        for (int j = i + 1; j < n_columnas; j++) {

          // Si encuentra que la condicion de simetria no se cumple devulve falso
            if (matriz[i][j] != matriz[j][i])
                return false;
        }
    }

    // SI todo ello se cumple, la matriz es simetrica
    return true;

}

/* 10 · double obtenerMaximo() y double obtenerMinimo()  
* Funciones para obtener el valor maximo y minimo de una matriz.
* Como precondicion, esta no debe de estar vacia.
*/ 

double Matriz::obtenerMaximo() const {

    // La precondicion es que la matriz no debe de estar vacia ya que sino no podemos analizar ningun elemento.
    assertdomjudge(n_filas > 0 && n_columnas > 0);

    // Se iniciliza de esta manera, matriz[0][0] ya que sino tira error porque los numeros pueden ser negativos tambien
    double max = matriz[0][0];

    //  Bucle que recorre la matriz entera
    for (int i = 0; i < n_filas; i++) {
        for (int j = 0; j < n_columnas; j++) {

            // Si se halla un numero mayor al anterior se añade a la variable
            if (matriz[i][j] > max) {
                max = matriz[i][j];
            }
        }
    }

    return max;
}

// Lo mismo que maximo pero en este caso hallando el minimo con la condicion en el bucle (<).
double Matriz::obtenerMinimo() const {

    assertdomjudge(n_filas > 0 && n_columnas > 0);

    double min = matriz[0][0];

    for (int i = 0; i < n_filas; i++) {
        for (int j = 0; j < n_columnas; j++) {
            if (matriz[i][j] < min) {
                min = matriz[i][j];
            }
        }
    }

    return min;
}

/* 11 · double calcularDeterminante()
* Funcion que calcula el determinante de una matriz mediante el metodo de los adjuntos 
* realizando llamadas recursivas a las matrices de dimensiones menores-
* La explicacion entera de este algoritmo bastante laborioso esta entera en el codigo:
*/

double Matriz::calcularDeterminante() const {

    // 11.1 · Precondiciones
    // Un determinante solo está definido para matrices cuadradas (mismo nº filas y columnas)
    assertdomjudge(n_filas == n_columnas);

    // Si la matriz es 0x0, no tiene sentido calcular determinante en este contexto
    assertdomjudge(n_filas > 0);

    // Guardamos el tamaño (n x n)
    int n = n_filas;

    // 11.2 · Casos base (para detener la recursión)
    // Caso 1: matriz 1x1 => determinante es su único elemento
    if (n == 1) {
        return matriz[0][0];
    }

    // Caso 2: matriz 2x2 => fórmula directa:
    // |a b|  det = ad - bc
    // |c d|
    if (n == 2) {
        return matriz[0][0] * matriz[1][1] - matriz[0][1] * matriz[1][0];
    }

    // 11.3 · cCAso general (n >= 3): expansión por cofactores (fila 0)
    // Fórmula:
    // det(A) = Σ [ (-1)^(0+j) * A[0][j] * det(menor(0,j)) ]
    // donde menor(0,j) es la matriz que queda al quitar fila 0 y columna j.

    double det = 0.0;  // aqui iremos acumulando la suma final

    // Recorremos las columnas de la primera fila (fila 0)
    for (int j = 0; j < n; j++) {

        // a = elemento de la primera fila, columna j
        double a = matriz[0][j];

        // Optimización: si a es 0, ese término aporta 0 al determinante
        // porque: signo * 0 * det(menor) = 0
        if (a == 0.0) continue;

        // 11.4 ·  contrsuir la matriz menor de tamaño (n-1)x(n-1)
        // Quitamos:
        // - la fila 0
        // - la columna j
        Matriz menor(n - 1, n - 1);

        // "mi" = fila en la submatriz 
        int mi = 0;

        // Recorremos filas de la matriz original, empezando desde 1 (para saltarnos la fila 0)
        for (int i = 1; i < n; i++) {

            // "mj" = columna en la submatriz 
            int mj = 0;

            // Recorremos columnas de la matriz original
            for (int k = 0; k < n; k++) {

                // Si la columna es la j que queremos eliminar, la saltamos
                if (k == j) {
                    continue;
                }

                // Copiamos el elemento (i,k) de la matriz original
                // en la posición (mi,mj) de la submatriz
                menor.matriz[mi][mj] = matriz[i][k];

                // avanzamos columna en la submatriz
                mj++;
            }

            // avanzamos fila en la submatriz
            mi++;
        }

        // 11.5 · calcular el signo (-1)^(0+j)
        // Con fila 0:
        // - si j es par => signo = +1
        // - si j es impar => signo = -1
        double signo;

        if (j % 2 == 0) {
            signo = 1.0;
        } else {
            signo = -1.0;
        }

        // 11.6 · llamada recursiva
        // Calculamos el determinante del menor y de nuevo:
        // det += signo * a * det(menor)
        det += signo * a * menor.calcularDeterminante();
    }

    // 7) RESULTADO FINAL
    return det;
}


/* 11 · void rellenarManual()
* Función dada por el docente que rellena una matriz de forma manual.
* De esta forma pide al usuario elemento a elemento para formar la matriz.
*/

void Matriz::rellenarManual()
{
  double elemento;
  for (int i = 0; i < n_filas; i++)
    {
      cout << "Fila " << i << endl;
      for (int j = 0; j < n_columnas; j++)
	{
	  cout << "Elemento " << j  << endl;
	  cin >> elemento;
	  matriz[i][j] = elemento;
        }
      cout << endl;
    }
  
}

/* 12 · void rellenarAleatorio(long seed)
* Función dada por el docente que rellena una mtriz de forma aleatoria
* mediante una semilla que elije el usuario.
*/

void Matriz::rellenarAleatorio(long seed)
{
  srand(seed);
  for (int i = 0; i < n_filas; i++)
    for (int j = 0; j < n_columnas; j++)
      matriz[i][j]=rand();
  
}


/* 13 · void mostrarMatriz()
* Función dada por el docente que saca por pantalla una matriz.
*/

void Matriz::mostrarMatriz()
{
  for (int i = 0; i < n_filas; i++)
      {
	for (int j = 0; j < n_columnas; j++)
	  cout << matriz[i][j] << " ";       
        cout << endl;
    }
}

/* 14 · Operador asignación
* Función dada por el docente que asigna una matriz origen a otra destino.
*/

Matriz& Matriz::operator= (const Matriz &m)
{

  // Condiciomal necesario aunque me hayas dado la funcion ya que sino da error porque this y &m apuntan al mismo objeto
  // y si esto pasa se borra la propia memoria antes de salir con el deleye del if siguiente.
  if (this == &m) return *this;

  if(matriz!=NULL)
    {
      for (int i = 0; i < n_filas; i++)
	delete[] matriz[i];
      
      delete[] matriz;
      matriz=NULL;
    }

  this->n_filas=m.n_filas;
  this->n_columnas=m.n_columnas;
  this->matriz=NULL;
  if(n_filas>0 && n_columnas>0)
    {
      matriz= new double *[n_filas];
  
      for (int i = 0; i < n_filas; i++)
	{
	  matriz[i] = new double[n_columnas];  
	  for(int j=0; j <n_columnas; j++)
	    matriz[i][j]=m.matriz[i][j];
	}
    }
  
    return(*this); 
}