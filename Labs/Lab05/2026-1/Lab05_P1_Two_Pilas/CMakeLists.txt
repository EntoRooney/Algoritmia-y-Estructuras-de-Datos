cmake_minimum_required(VERSION 4.0)
project(Arboles)

set(CMAKE_CXX_STANDARD 20)

add_executable(Arboles main.cpp
        BibliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.cpp
        BibliotecaPila/funcionesPila.cpp)
