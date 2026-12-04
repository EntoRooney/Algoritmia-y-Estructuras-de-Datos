//Fecha:  sábado 06 Setiembre 2025 
//Autor: Ana Roncal 

#ifndef COLA_ELEMENTOCOLA_H
#define COLA_ELEMENTOCOLA_H
struct NodoArbolBinarioBusqueda;

struct ElementoCola {
    int codigo;
    char nombre[30];
    char especialidad[30];
    float creditos;
    struct NodoArbolBinarioBusqueda *nodo;
};
#endif //COLA_ELEMENTOCOLA_H
