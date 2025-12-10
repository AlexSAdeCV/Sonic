#ifndef TIENDA_CONTROLLER_H
#define TIENDA_CONTROLLER_H

#include <iostream>
#include <string>
#include "ListaMuebles.h"
#include "Silla.h"
#include "Mesa.h"
#include "Escritorio.h"

using namespace std;

class Tienda {
public:
    static void agregarMueble(ListaMuebles& lista) {
        int tipo;
        string nombre;
        float precio, al, an, la;
        int stock;

        cout << "\n--- REGISTRAR NUEVO MUEBLE ---" << endl;
        cout << "1. Silla" << endl;
        cout << "2. Mesa" << endl;
        cout << "3. Escritorio" << endl;
        cout << "Seleccione el tipo: ";
        cin >> tipo;

        // Validacion simple de tipo
        if (tipo < 1 || tipo > 3) {
            cout << "Tipo no valido. Cancelando..." << endl;
            return;
        }

        // NO PEDIMOS NI GENERAMOS ID AQUI.
        // La lista lo hara automaticamente al insertar al final.

        cout << "Nombre del producto: "; cin.ignore(); getline(cin, nombre);
        cout << "Precio de venta: $"; cin >> precio;
        cout << "Stock inicial: "; cin >> stock;
        cout << "Dimensiones (Alto Ancho Largo): "; cin >> al >> an >> la;

        // --- CREACION DE OBJETOS ---
        // Nota el primer parametro "": Es el ID vacio.

        if (tipo == 1) {
            string mat;
            cout << "Material: "; cin >> mat;
            // Pasamos "" como ID
            lista.agregarMueble(new Silla("", nombre, precio, stock, al, an, la, mat));
        }
        else if (tipo == 2) {
            string forma;
            cout << "Forma: "; cin >> forma;
            // Pasamos "" como ID
            lista.agregarMueble(new Mesa("", nombre, precio, stock, al, an, la, forma));
        }
        else if (tipo == 3) {
            int cajones;
            cout << "Num. Cajones: "; cin >> cajones;
            // Pasamos "" como ID
            lista.agregarMueble(new Escritorio("", nombre, precio, stock, al, an, la, cajones));
        }

        // 4. GUARDAR CAMBIOS
        GestorArchivos::guardarInventario(lista);
        cout << ">> Inventario actualizado y guardado en JSON." << endl;
    }

    // ... El resto de tus métodos (vender, eliminar, etc.) se quedan igual ...
    static void eliminarProducto(ListaMuebles& lista) {
        string id;
        cout << "\n--- ELIMINAR PRODUCTO ---" << endl;
        cout << "Ingrese el ID del mueble a eliminar: ";
        cin >> id;

        // Llamamos a la lógica de la lista (borra y renumera los siguientes)
        lista.eliminarMueble(id);

        // Guardamos los cambios
        GestorArchivos::guardarInventario(lista);
    }

    static void venderMueble(ListaMuebles& lista) {
        string id;
        int cantidad;
        cout << "\n--- MODULO DE VENTAS ---" << endl;
        cout << "ID del producto a vender: "; cin >> id;

        Mueble* m = lista.buscarMueble(id);

        if (m != nullptr) {
            cout << "Producto: " << m->getNombre() << " | Stock: " << m->getStock() << endl;
            cout << "Cantidad a vender: "; cin >> cantidad;

            if (m->getStock() >= cantidad) {
                m->disminuirStock(cantidad);
                float total = cantidad * m->getPrecio();
                cout << ">> Venta procesada. Total a cobrar: $" << total << endl;
            } else {
                cout << "Error: Stock insuficiente." << endl;
            }
        } else {
            cout << "Error: Producto no encontrado." << endl;
        }
    }

    static void reabastecerStock(ListaMuebles& lista) {
        string id;
        int cantidad;
        cout << "\n--- REABASTECIMIENTO ---" << endl;
        cout << "ID del producto: "; cin >> id;
        Mueble* m = lista.buscarMueble(id);

        if (m) {
            cout << "Stock actual: " << m->getStock() << ". Cantidad a agregar: ";
            cin >> cantidad;
            m->aumentarStock(cantidad);
            cout << "Nuevo stock: " << m->getStock() << endl;
        } else {
            cout << "Producto no encontrado." << endl;
        }
    }

    static void modificarProducto(ListaMuebles& lista) {
        string id;
        cout << "\n--- MODIFICAR PRODUCTO ---" << endl;
        cout << "Ingrese ID: "; cin >> id;
        Mueble* m = lista.buscarMueble(id);

        if (m) {
            int opc;
            cout << "1. Modificar Nombre\n2. Modificar Precio\nOpcion: "; cin >> opc;
            if (opc == 1) {
                string n;
                cout << "Nuevo Nombre: "; cin.ignore(); getline(cin, n);
                m->setNombre(n);
            } else if (opc == 2) {
                float p; cout << "Nuevo Precio: "; cin >> p;
                m->setPrecio(p);
            }
            GestorArchivos::guardarInventario(lista);
            cout << ">> Cambios guardados." << endl;
        } else {
            cout << "Producto no encontrado." << endl;
        }
    }
};

#endif