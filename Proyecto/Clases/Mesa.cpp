#include "Mesa.h"

Mesa::Mesa(string id, string nombre, float precio, int stock, float al, float an, float la, string f)
    : Mueble(id, nombre, precio, stock, al, an, la) {
    this->forma = f;
}

void Mesa::mostrarInfo() {
    Mueble::mostrarInfo(); // Info base
    cout << "Tipo: Mesa | Forma: " << this->forma << endl;
    cout << "-----------------------------------" << endl;
}

string Mesa::getForma() { return this->forma; }