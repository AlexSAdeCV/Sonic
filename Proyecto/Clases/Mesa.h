#ifndef PROYECTO_MESA_H
#define PROYECTO_MESA_H

#include "Mueble.h"

class Mesa : public Mueble {
private:
    string forma;

public:
    Mesa(string id, string nombre, float precio, int stock, float al, float an, float la, string forma);

    void mostrarInfo() override;

    string getForma();
    string getTipo() override { return "Mesa"; }
};

#endif //PROYECTO_MESA_H