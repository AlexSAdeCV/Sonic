#ifndef JSON_UTILS_H
#define JSON_UTILS_H
#include <string>
#include <iostream>

using namespace std;

// Función auxiliar para extraer el valor de una clave JSON simple
// Ejemplo: Si la linea es {"user":"juan"}, buscar "user" retorna "juan"
string extraerValorJson(string linea, string clave) {
    string key = "\"" + clave + "\":";
    size_t pos = linea.find(key);
    if (pos == string::npos) return ""; // No encontrado

    // Avanzamos hasta donde empieza el valor
    pos += key.length();

    // Verificamos si es string (tiene comillas) o numero
    bool esString = (linea[pos] == '\"');
    if (esString) pos++; // Saltamos la comilla inicial

    size_t fin;
    if (esString) {
        fin = linea.find("\"", pos); // Buscamos comilla de cierre
    } else {
        fin = linea.find_first_of(",}", pos); // Buscamos fin del numero
    }

    return linea.substr(pos, fin - pos);
}

#endif