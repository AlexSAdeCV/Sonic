#ifndef PROYECTO_SILLA_H
#define PROYECTO_SILLA_H

#include "Mueble.h" // Importamos al Padre

// La herencia se define con ": public Mueble"
class Silla : public Mueble {
private:
    string material; // Atributo exclusivo de Silla

public:
    Silla(string id, string nombre, float precio, int stock, float al, float an, float la, string material);

    void mostrarInfo() override;

    string getMaterial();
    string getTipo() override { return "Silla"; }
};

#endif //PROYECTO_SILLA_H