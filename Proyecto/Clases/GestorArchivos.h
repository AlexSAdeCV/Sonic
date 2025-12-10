#ifndef GESTOR_ARCHIVOS_H
#define GESTOR_ARCHIVOS_H

#include <fstream>
#include <vector>
#include "ListaMuebles.h"
#include "Usuario.h"
#include "Silla.h"
#include "Mesa.h"
#include "Escritorio.h"
#include "JsonUtils.h"

class GestorArchivos {
public:
    // --- GUARDAR INVENTARIO EN JSON ---
    static void guardarInventario(ListaMuebles& lista) {
        ofstream archivo("inventario.json");
        archivo << "[\n";
        
        Nodo* aux = lista.getCabeza(); // Necesitas añadir getCabeza() en ListaMuebles
        while (aux != nullptr) {
            Mueble* m = aux->getDato();
            
            // Inicio del objeto JSON
            archivo << "  { ";
            
            // Identificamos el tipo para saber reconstruirlo luego
            // (Esto es un truco simple usando RTTI o flags manuales)
            // Aquí asumimos que guardamos un campo "tipo"
            
            // Campos comunes
            archivo << "\"id\":\"" << m->getId() << "\", ";
            archivo << "\"nombre\":\"" << m->getNombre() << "\", ";
            archivo << "\"precio\":" << m->getPrecio() << ", ";
            archivo << "\"stock\":" << m->getStock() << ", ";
            archivo << "\"altura\":" << m->getAltura() << ", ";
            archivo << "\"ancho\":" << m->getAncho() << ", ";
            archivo << "\"largo\":" << m->getLargo() << ", ";
            // Nota: Para simplificar, no guardo dimensiones ni especificos aquí, 
            // pero deberías hacerlo igual siguiendo este patrón.
            
            // Para saber qué clase es al leer (Polimorfismo manual)
            // Necesitas un metodo virtual getTipo() en tus clases
            archivo << "\"tipo\":\"" << m->getTipo() << "\""; 

            archivo << " }";
            
            if (aux->getSiguiente() != nullptr) archivo << ",";
            archivo << "\n";
            aux = aux->getSiguiente();
        }
        archivo << "]\n";
        archivo.close();
        cout << ">> Inventario guardado en inventario.json" << endl;
    }

    // --- CARGAR INVENTARIO DESDE JSON ---
    static void cargarInventario(ListaMuebles& lista) {
        ifstream archivo("inventario.json");
        if (!archivo.is_open()) return; // Si no existe, no hacemos nada

        string linea;
        while (getline(archivo, linea)) {
            if (linea.find("{") != string::npos) {
                string tipo = extraerValorJson(linea, "tipo");
                string id = extraerValorJson(linea, "id");
                string nombre = extraerValorJson(linea, "nombre");
                float precio = stof(extraerValorJson(linea, "precio")); // stof convierte string a float
                float altura = stoi(extraerValorJson(linea, "altura"));
                float ancho = stof(extraerValorJson(linea, "ancho"));
                float largo = stof(extraerValorJson(linea, "largo"));
                int stock = stoi(extraerValorJson(linea, "stock"));


                // Reconstruimos según el tipo (Simplificado, faltan atributos especificos)
                if (tipo == "Silla") {
                    lista.agregarMueble(new Silla(id, nombre, precio, stock, altura,ancho,largo, "Generico"));
                } else if (tipo == "Mesa") {
                    lista.agregarMueble(new Mesa(id, nombre, precio, stock, altura,ancho,largo, "Generica"));
                } else if (tipo == "Escritorio") {
                    lista.agregarMueble(new Escritorio(id, nombre, precio, stock, altura,ancho,largo, 0));
                }
            }
        }
        archivo.close();
    }

    // --- CARGAR USUARIOS ---
    // Retorna un vector de usuarios validos
    static vector<Usuario> cargarUsuarios() {
        vector<Usuario> usuarios;
        ifstream archivo("usuarios.json");
        
        // Si no existe, creamos un admin por defecto
        if (!archivo.is_open()) {
            ofstream nuevo("usuarios.json");
            nuevo << "[{\"email\":\"admin\",\"pass\":\"1234\",\"nivel\":1}]";
            nuevo.close();
            usuarios.push_back(Usuario("admin", "1234", 1));
            return usuarios;
        }

        string linea;
        while (getline(archivo, linea)) {
            // Buscamos patrones simples
            if (linea.find("email") != string::npos) {
                string e = extraerValorJson(linea, "email");
                string p = extraerValorJson(linea, "pass");
                int n = stoi(extraerValorJson(linea, "nivel"));
                usuarios.push_back(Usuario(e, p, n));
            }
        }
        return usuarios;
    }
};

#endif