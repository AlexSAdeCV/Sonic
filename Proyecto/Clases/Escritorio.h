#ifndef PROYECTO_ESCRITORIO_H
#define PROYECTO_ESCRITORIO_H

#include "Mueble.h"

class Escritorio : public Mueble {
private:
    int numCajones;

public:
    Escritorio(string id, string nombre, float precio, int stock, float al, float an, float la, int cajones);

    void mostrarInfo() override;

    string getTipo() override { return "Escritorio"; }

    int getNumCajones();
};

#endif //PROYECTO_ESCRITORIO_H