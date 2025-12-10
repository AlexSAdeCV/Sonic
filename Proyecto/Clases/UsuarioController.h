#ifndef USUARIO_CONTROLLER_H
#define USUARIO_CONTROLLER_H

#include <vector>
#include <iostream>
#include <fstream>
#include "Usuario.h"

// Función auxiliar simple para guardar usuarios en JSON (versión vector)
void guardarUsuariosJSON(const vector<Usuario>& usuarios) {
    ofstream archivo("usuarios.json");
    archivo << "[\n";
    for (size_t i = 0; i < usuarios.size(); i++) {
        Usuario u = usuarios[i];
        archivo << "  { \"id\":" << (i+1) << ", \"email\":\"" << u.get_usuario_email() 
                << "\", \"pass\":\"" << u.get_usuario_password() 
                << "\", \"nivel\":" << u.get_usuario_nivel() << " }";
        if (i < usuarios.size() - 1) archivo << ",";
        archivo << "\n";
    }
    archivo << "]\n";
    archivo.close();
}

class UsuarioController {
public:
    static void agregarUsuario(vector<Usuario>& usuarios) {
        string email, pass;
        int nivel;
        cout << "\n--- NUEVO USUARIO ---" << endl;
        cout << "Email: "; cin >> email;
        cout << "Password: "; cin >> pass;
        cout << "Nivel (1=Admin, 2=Vendedor): "; cin >> nivel;

        usuarios.push_back(Usuario(email, pass, nivel));
        
        guardarUsuariosJSON(usuarios); // Actualiza JSON
        cout << "Usuario agregado. ID asignado: " << usuarios.size() << endl;
    }

    static void listarUsuarios(vector<Usuario>& usuarios) {
        cout << "\n--- LISTA DE USUARIOS ---" << endl;
        for (size_t i = 0; i < usuarios.size(); i++) {
            // El ID es su indice + 1
            cout << "ID: " << (i + 1) << " | " << usuarios[i].get_usuario_email() 
                 << " | Nivel: " << usuarios[i].get_usuario_nivel() << endl;
        }
    }

    static void eliminarUsuario(vector<Usuario>& usuarios) {
        int id;
        listarUsuarios(usuarios);
        cout << "Ingrese el ID del usuario a eliminar: "; cin >> id;

        // Validar rango (ID 1 es indice 0)
        if (id > 0 && id <= usuarios.size()) {
            // El usuario administrador principal (ID 1) no debería borrarse a sí mismo
            // pero para este ejemplo lo permitiremos o puedes poner un if (id == 1) return;
            
            usuarios.erase(usuarios.begin() + (id - 1));
            
            cout << "Usuario eliminado. Los IDs se han recorrido automaticamente." << endl;
            guardarUsuariosJSON(usuarios);
        } else {
            cout << "ID invalido." << endl;
        }
    }

    static void modificarUsuario(vector<Usuario>& usuarios) {
        int id;
        listarUsuarios(usuarios);
        cout << "Ingrese ID a modificar: "; cin >> id;

        if (id > 0 && id <= usuarios.size()) {
            Usuario& u = usuarios[id - 1]; // Referencia para modificar el original
            string nuevoPass;
            cout << "Usuario seleccionado: " << u.get_usuario_email() << endl;
            cout << "Nuevo Password: "; cin >> nuevoPass;
            
            u.set_usuario_password(nuevoPass);
            
            guardarUsuariosJSON(usuarios);
            cout << "Contraseña actualizada." << endl;
        }
    }
};

#endif