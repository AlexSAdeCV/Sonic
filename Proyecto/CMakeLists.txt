cmake_minimum_required(VERSION 4.0)
project(Proyecto)

set(CMAKE_CXX_STANDARD 20)

add_executable(Proyecto main.cpp
        Clases/Usuario.cpp
        Clases/Usuario.h
        Clases/Mueble.cpp
        Clases/Mueble.h
        Clases/Silla.cpp
        Clases/Silla.h
        Clases/Mesa.cpp
        Clases/Mesa.h
        Clases/Escritorio.cpp
        Clases/Escritorio.h
        Clases/Nodo.h
        Clases/ListaMuebles.cpp
        Clases/ListaMuebles.h
        Clases/JsonUtils.h
        Clases/GestorArchivos.h
        Clases/Tienda.h
        Clases/UsuarioController.h
)
