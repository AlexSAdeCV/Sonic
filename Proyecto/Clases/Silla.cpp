#include "Silla.h"

Silla::Silla(string id, string nombre, float precio, int stock, float al, float an, float la, string mat)
    : Mueble(id, nombre, precio, stock, al, an, la) { // <--- Llamada al constructor del Padre
    this->material = mat;
}

void Silla::mostrarInfo() {
    Mueble::mostrarInfo();
    cout << "Tipo: Silla | Material: " << this->material << endl;
    cout << "-----------------------------------" << endl;
}

string Silla::getMaterial() {
    return this->material;
}