#ifndef PROYECTO_MUEBLE_H
#define PROYECTO_MUEBLE_H

#include <string>
#include <iostream>
using namespace std;

class Mueble {
protected:
    string id;
    string nombre;
    float precio;
    int stock;

    float altura;
    float ancho;
    float largo;

public:
    Mueble(string id, string nombre, float precio, int stock, float al, float an, float la);

    virtual ~Mueble();

    virtual void mostrarInfo();

    string getId();
    string getNombre();
    float getPrecio();
    int getStock();
    float getAltura();
    float getAncho();
    float getLargo();
    void aumentarStock(int cantidad);
    void setId(string nuevoId);
    void setNombre(string nuevoNombre);
    void setPrecio(float nuevoPrecio);

    void disminuirStock(int cantidad);
    virtual string getTipo() { return "Mueble"; }
};

#endif //PROYECTO_MUEBLE_H