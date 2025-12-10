#ifndef PROYECTO_NODO_H
#define PROYECTO_NODO_H

#include "Mueble.h"

class Nodo {
private:
    Mueble* dato;
    Nodo* siguiente;

public:
    Nodo(Mueble* m, Nodo* sig = nullptr) {
        this->dato = m;
        this->siguiente = sig;
    }

    Mueble* getDato() { return dato; }

    Nodo* getSiguiente() { return siguiente; }
    void setSiguiente(Nodo* sig) { this->siguiente = sig; }
};

#endif //PROYECTO_NODO_H