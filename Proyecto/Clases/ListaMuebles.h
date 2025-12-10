#ifndef PROYECTO_LISTAMUEBLES_H
#define PROYECTO_LISTAMUEBLES_H

#include <iostream>
#include <string>
#include "Nodo.h"   // Necesario para conocer la estructura del nodo
#include "Mueble.h" // Necesario para manejar los punteros a Mueble

using namespace std;

class ListaMuebles {
private:
    Nodo* cabeza; // Puntero al inicio de la lista

public:
    // Constructor: Inicializa la lista vacía
    ListaMuebles();

    // --- MÉTODOS PRINCIPALES ---

    // Agrega un mueble al FINAL de la lista (para mantener orden 1, 2, 3...)
    void agregarMueble(Mueble* nuevoMueble);

    // Busca un mueble por su ID y devuelve el puntero (o nullptr si no existe)
    Mueble* buscarMueble(string idBusqueda);

    // Elimina un mueble y actualiza los IDs de los siguientes para no dejar huecos
    void eliminarMueble(string id);

    // Imprime en consola todos los muebles
    void mostrarInventario();

    // --- MÉTODOS DE UTILIDAD ---

    // Permite al GestorArchivos acceder a la lista para guardarla
    Nodo* getCabeza() { return this->cabeza; }

    // Genera el siguiente ID basado en el conteo total (Auxiliar)
    string generarSiguienteId();

    // Renumera toda la lista desde 1 (Auxiliar por si se corrompen los IDs)
    void renumerarIDs();
};

#endif // PROYECTO_LISTAMUEBLES_H