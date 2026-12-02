#include "Nodo.h" 

class Cola{
 private:
  Nodo *principio; // Punteri al primer nodo de la cola
  Nodo *final; // Puntero al ultimo nodo de la cola.
 public:
  Cola();
  void encolar(int num);  
  int desencolar();
  bool estaVacia();  
};

