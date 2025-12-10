//
// Created by alexa on 03/12/2025.
//

#include "Usuario.h"
#include  <string>

Usuario::Usuario(string e, string p, int n) {
    set_usuario_email(e);
    set_usuario_password(p);
    set_usuario_nivel(n);
}

void Usuario::set_usuario_email(string p) {
    this->Email = p;
}

void Usuario::set_usuario_password(string ps) {
    this->Password = ps;
}

void Usuario::set_usuario_nivel(int n) {
    this->Nivel = n;
}

string Usuario::get_usuario_email() {
    return this->Email;
}
string Usuario::get_usuario_password() {
    return this->Password;
}
int Usuario::get_usuario_nivel() {
    return this->Nivel;
}