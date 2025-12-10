#include "ListaMuebles.h"

// Constructor
ListaMuebles::ListaMuebles() {
    this->cabeza = nullptr;
}

// --- 1. AGREGAR AL FINAL (Para mantener orden 1 -> 2 -> 3) ---
void ListaMuebles::agregarMueble(Mueble* nuevoMueble) {
    // CASO A: La lista está vacía
    if (cabeza == nullptr) {
        // Envolvemos el mueble en un Nodo
        cabeza = new Nodo(nuevoMueble);

        // Si no tiene ID, es el primero -> ID "1"
        if (nuevoMueble->getId().empty()) {
             nuevoMueble->setId("1");
        }
    }
    // CASO B: Insertar al final
    else {
        Nodo* aux = cabeza;
        // Recorremos hasta el último nodo
        while (aux->getSiguiente() != nullptr) {
            aux = aux->getSiguiente();
        }

        // Auto-ID: Tomamos el ID del último y sumamos 1
        if (nuevoMueble->getId().empty()) {
            int ultimoId = stoi(aux->getDato()->getId());
            nuevoMueble->setId(to_string(ultimoId + 1));
        }

        // Creamos el nodo y lo enganchamos al final
        Nodo* nuevoNodo = new Nodo(nuevoMueble);
        aux->setSiguiente(nuevoNodo);
    }

    cout << ">> Mueble agregado: " << nuevoMueble->getNombre()
         << " [ID: " << nuevoMueble->getId() << "]" << endl;
}

// --- 2. BUSCAR ---
Mueble* ListaMuebles::buscarMueble(string idBusqueda) {
    Nodo* aux = cabeza;
    while (aux != nullptr) {
        if (aux->getDato()->getId() == idBusqueda) {
            return aux->getDato();
        }
        aux = aux->getSiguiente();
    }
    return nullptr;
}

// --- 3. MOSTRAR ---
void ListaMuebles::mostrarInventario() {
    Nodo* aux = cabeza;
    if (aux == nullptr) {
        cout << "El inventario esta vacio." << endl;
        return;
    }
    cout << "\n=== INVENTARIO ACTUAL ===" << endl;
    while (aux != nullptr) {
        aux->getDato()->mostrarInfo();
        aux = aux->getSiguiente();
    }
}

// --- 4. GENERAR SIGUIENTE ID (Auxiliar) ---
string ListaMuebles::generarSiguienteId() {
    int contador = 1;
    Nodo* aux = cabeza;
    while(aux != nullptr) {
        contador++;
        aux = aux->getSiguiente();
    }
    return to_string(contador);
}

// --- 5. RENUMERAR TODO (Auxiliar) ---
void ListaMuebles::renumerarIDs() {
    int contador = 1;
    Nodo* aux = cabeza;
    while (aux != nullptr) {
        aux->getDato()->setId(to_string(contador));
        contador++;
        aux = aux->getSiguiente();
    }
}

// --- 6. ELIMINAR (Lógica corregida de reordenamiento) ---
void ListaMuebles::eliminarMueble(string id) {
    if (cabeza == nullptr) return;

    Nodo* aux = cabeza;
    Nodo* anterior = nullptr;

    // CASO CABEZA: Si borramos el primero
    if (aux->getDato()->getId() == id) {
        cabeza = aux->getSiguiente();
        delete aux;

        cout << ">> Primer producto eliminado. Recalculando IDs..." << endl;

        // Renumeramos desde el principio: 1, 2, 3...
        Nodo* temp = cabeza;
        int nuevoId = 1;
        while (temp != nullptr) {
            temp->getDato()->setId(to_string(nuevoId));
            nuevoId++;
            temp = temp->getSiguiente();
        }
        return;
    }

    // CASO INTERMEDIO: Buscar el nodo
    while (aux != nullptr && aux->getDato()->getId() != id) {
        anterior = aux;
        aux = aux->getSiguiente();
    }

    if (aux == nullptr) {
        cout << "Error: ID no encontrado." << endl;
        return;
    }

    // Obtenemos el ID del ANTERIOR (ej. "1") para seguir la cuenta desde ahí
    int contador = stoi(anterior->getDato()->getId());

    // Saltamos el nodo a borrar
    anterior->setSiguiente(aux->getSiguiente());

    // Guardamos referencia al siguiente para empezar a corregir IDs desde él
    Nodo* nodoParaCorregir = aux->getSiguiente();

    delete aux;
    cout << ">> Producto eliminado." << endl;

    // Solo corregimos los IDs de los nodos siguientes
    while (nodoParaCorregir != nullptr) {
        contador++; // 1 -> 2
        nodoParaCorregir->getDato()->setId(to_string(contador));
        nodoParaCorregir = nodoParaCorregir->getSiguiente();
    }
}