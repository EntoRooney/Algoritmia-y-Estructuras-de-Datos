cmake_minimum_required(VERSION 4.0)
project(Fija_CuevaIterativa)

set(CMAKE_CXX_STANDARD 20)

add_executable(Fija_CuevaIterativa main.cpp
        BIbliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.cpp
        BibliotecaPila/funcionesPila.cpp)
