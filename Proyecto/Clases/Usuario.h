//
// Created by alexa on 03/12/2025.
//

#ifndef PROYECTO_USUARIO_H
#define PROYECTO_USUARIO_H
#include <string>
using namespace std;

class Usuario {
public: Usuario(string e, string p, int n);
    public: string get_usuario_email();
    public: string get_usuario_password();
    public: int get_usuario_nivel();
    public: void set_usuario_email(string p);
    public: void set_usuario_password(string ps);
    public: void set_usuario_nivel(int n);

private:
    string Email;
    string Password;
    int Nivel;


};


#endif //PROYECTO_USUARIO_H