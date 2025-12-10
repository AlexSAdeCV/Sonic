#include "Mueble.h"

// Constructor: Inicializamos todas las variables
Mueble::Mueble(string id, string nombre, float precio, int stock, float al, float an, float la) {
    this->id = id;
    this->nombre = nombre;
    this->precio = precio;
    this->stock = stock;
    this->altura = al;
    this->ancho = an;
    this->largo = la;
}

// Destructor vacío (pero necesario)
Mueble::~Mueble() {}

// Implementación base de mostrarInfo
void Mueble::mostrarInfo() {
    cout << "ID: " << id << " | " << nombre << endl;
    cout << "Precio: $" << precio << " | Stock: " << stock << endl;
    cout << "Dimensiones: " << altura << "x" << ancho << "x" << largo << endl;
}

string Mueble::getId() { return this->id; }
string Mueble::getNombre() { return this->nombre; }
float Mueble::getPrecio() { return this->precio; }
int Mueble::getStock() { return this->stock; }
float Mueble::getAltura() { return this->altura; }
float Mueble::getAncho() { return this->ancho; }
float Mueble::getLargo() { return this->largo; }

void Mueble::aumentarStock(int cantidad) {
    if (cantidad > 0) {
        this->stock += cantidad;
        cout << "Stock aumentado. Nuevo total: " << this->stock << endl;
    } else {
        cout << "Error: No se puede aumentar una cantidad negativa." << endl;
    }
}

void Mueble::disminuirStock(int cantidad) {
    if (stock >= cantidad) {
        this->stock -= cantidad;
    } else {
        cout << "Error: No hay suficiente stock." << endl;
    }
}

void Mueble::setId(string nuevoId) { this->id = nuevoId; }
void Mueble::setNombre(string nuevoNombre) { this->nombre = nuevoNombre; }
void Mueble::setPrecio(float nuevoPrecio) { this->precio = nuevoPrecio; }