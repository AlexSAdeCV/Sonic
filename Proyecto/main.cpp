#include <iostream>
#include <vector>
#include <string>

// Importamos todas nuestras piezas
#include "Clases/Usuario.h"
#include "Clases/ListaMuebles.h"
#include "Clases/GestorArchivos.h"
#include "Clases/Tienda.h"
#include "Clases/UsuarioController.h"

using namespace std;

// --- FUNCION DE LOGIN ---
// Verifica credenciales contra el vector de usuarios cargado
Usuario* login(vector<Usuario>& usuarios) {
    string email, pass;
    cout << "\n========================================" << endl;
    cout << "      LOGIN KARPICENTRO (POS)      " << endl;
    cout << "========================================" << endl;
    cout << "Usuario (Email): "; cin >> email;
    cout << "Password: "; cin >> pass;

    for (size_t i = 0; i < usuarios.size(); i++) {
        if (usuarios[i].get_usuario_email() == email && 
            usuarios[i].get_usuario_password() == pass) {
            return &usuarios[i]; // Retornamos puntero al usuario encontrado
        }
    }
    return nullptr; // Credenciales incorrectas
}

// --- MENUS DE OPCIONES ---

void mostrarMenuAdmin() {
    cout << "\n----------- MENU ADMINISTRADOR -----------" << endl;
    cout << "1. Ver Inventario Completo" << endl;
    cout << "2. Realizar Venta" << endl;
    cout << "3. Agregar Nuevo Mueble" << endl;
    cout << "4. Reabastecer Stock (Compra a Proveedor)" << endl;
    cout << "5. Gestionar Usuarios (Crear/Borrar/Listar)" << endl;
    cout << "6. Mantenimiento Productos (Modificar/Eliminar)" << endl;
    cout << "0. Guardar y Salir" << endl;
    cout << "------------------------------------------" << endl;
    cout << "Seleccione una opcion: ";
}

void mostrarMenuVendedor() {
    cout << "\n----------- MENU VENDEDOR -----------" << endl;
    cout << "1. Ver Inventario Completo" << endl;
    cout << "2. Realizar Venta" << endl;
    cout << "0. Guardar y Salir" << endl;
    cout << "-------------------------------------" << endl;
    cout << "Seleccione una opcion: ";
}

// --- PROGRAMA PRINCIPAL ---

int main() {
    // 1. CARGA INICIAL DE DATOS (PERSISTENCIA)
    cout << "Cargando sistema..." << endl;
    ListaMuebles inventario;
    GestorArchivos::cargarInventario(inventario); // Carga inventario.json
    
    // Carga usuarios.json (Si no existe, crea admin/1234 por defecto)
    vector<Usuario> usuarios = GestorArchivos::cargarUsuarios();

    // 2. PROCESO DE AUTENTICACION
    Usuario* usuarioActual = nullptr;
    int intentos = 3;

    while (intentos > 0 && usuarioActual == nullptr) {
        usuarioActual = login(usuarios);
        
        if (usuarioActual == nullptr) {
            intentos--;
            cout << ">> Error: Credenciales incorrectas. Intentos restantes: " << intentos << endl;
        }
    }

    // Si falló 3 veces, cerramos el programa
    if (usuarioActual == nullptr) {
        cout << ">> Sistema bloqueado por seguridad. Contacte al soporte." << endl;
        return 0;
    }

    // Bienvenida
    int nivel = usuarioActual->get_usuario_nivel(); // 1=Admin, 2=Vendedor
    string rol = (nivel == 1) ? "ADMINISTRADOR" : "VENDEDOR";
    cout << "\n>> Acceso Concedido. Bienvenido " << usuarioActual->get_usuario_email() << endl;
    cout << ">> Rol: " << rol << endl;

    // 3. BUCLE PRINCIPAL DEL SISTEMA
    int opcion = -1;
    do {
        // Mostramos el menú correspondiente al rol
        if (nivel == 1) mostrarMenuAdmin();
        else mostrarMenuVendedor();

        cin >> opcion;

        // VALIDACIÓN DE SEGURIDAD
        // Si un vendedor intenta acceder a opciones de Admin (3, 4, 5, 6), lo bloqueamos
        if (nivel != 1 && (opcion >= 3 && opcion <= 6)) {
            cout << "\n>> ACCESO DENEGADO: Requiere permisos de Administrador." << endl;
            continue; 
        }

        switch (opcion) {
            case 1: 
                // VER INVENTARIO
                inventario.mostrarInventario();
                break;

            case 2: 
                // VENDER (Accesible para todos)
                Tienda::venderMueble(inventario);
                // Guardamos automáticamente tras una venta
                GestorArchivos::guardarInventario(inventario);
                break;

            case 3: 
                // AGREGAR MUEBLE (Solo Admin)
                Tienda::agregarMueble(inventario);
                break;

            case 4: 
                // REABASTECER / COMPRAR (Solo Admin)
                Tienda::reabastecerStock(inventario);
                GestorArchivos::guardarInventario(inventario);
                break;

            case 5: 
                // GESTION DE USUARIOS (Solo Admin)
                {
                    int subOpc;
                    cout << "\n--- GESTION DE USUARIOS ---" << endl;
                    cout << "1. Listar Usuarios\n2. Agregar Usuario\n3. Eliminar Usuario\n4. Modificar Password\nOp: ";
                    cin >> subOpc;
                    
                    if (subOpc == 1) UsuarioController::listarUsuarios(usuarios);
                    else if (subOpc == 2) UsuarioController::agregarUsuario(usuarios);
                    else if (subOpc == 3) UsuarioController::eliminarUsuario(usuarios);
                    else if (subOpc == 4) UsuarioController::modificarUsuario(usuarios);
                    else cout << "Opcion invalida." << endl;
                }
                break;

            case 6: 
                // MANTENIMIENTO PRODUCTOS (Solo Admin)
                {
                    int subOpc;
                    cout << "\n--- MANTENIMIENTO PRODUCTOS ---" << endl;
                    cout << "1. Modificar Mueble (Nombre/Precio)\n2. Eliminar Mueble (Borrado fisico)\nOp: ";
                    cin >> subOpc;

                    if (subOpc == 1) Tienda::modificarProducto(inventario);
                    else if (subOpc == 2) Tienda::eliminarProducto(inventario);
                    else cout << "Opcion invalida." << endl;
                }
                break;

            case 0:
                cout << "\nGuardando todos los datos..." << endl;
                GestorArchivos::guardarInventario(inventario);
                // Los usuarios ya se guardan en el controlador, pero no está de más asegurar si quisieras
                cout << "Saliendo del sistema. Hasta pronto!" << endl;
                break;

            default:
                cout << ">> Opcion no reconocida. Intente de nuevo." << endl;
        }

    } while (opcion != 0);

    return 0;
}