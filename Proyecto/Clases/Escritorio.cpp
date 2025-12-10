#include "Escritorio.h"

Escritorio::Escritorio(string id, string nombre, float precio, int stock, float al, float an, float la, int c)
    : Mueble(id, nombre, precio, stock, al, an, la) {
    this->numCajones = c;
}

void Escritorio::mostrarInfo() {
    Mueble::mostrarInfo();
    cout << "Tipo: Escritorio | Cajones: " << this->numCajones << endl;
    cout << "-----------------------------------" << endl;
}

int Escritorio::getNumCajones() { return this->numCajones; }