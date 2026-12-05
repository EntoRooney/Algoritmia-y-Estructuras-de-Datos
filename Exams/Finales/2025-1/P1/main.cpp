#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;
#include "BibliotecaArbolBinarioBusqueda/ArbolBinarioBusqueda.h"
#include "BibliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.h"


struct NodoArbolBinarioBusqueda *construirBalanceado(int arr[], int inicio, int final) {
    if (inicio > final) return nullptr;
    int medio = (inicio + final) / 2;
    struct NodoArbolBinarioBusqueda *izquierda = construirBalanceado(arr, inicio, medio - 1);
    struct NodoArbolBinarioBusqueda *derecha = construirBalanceado(arr, medio + 1, final);
    struct NodoArbolBinarioBusqueda *nodo = nullptr;
    plantarNodoArbolBinario(nodo, izquierda, {arr[medio]}, derecha);
    return nodo;
}

void construirBalanceado(struct ArbolBinarioBusqueda &arbol, int arr[], int n) {
    construir(arbol);
    arbol.raiz = construirBalanceado(arr, 0, n - 1);
}

int main() {
    int arr[] = {2, 4, 6, 8, 10, 12, 14};
    int n = sizeof(arr) / sizeof(arr[0]);

    struct ArbolBinarioBusqueda arbol;

    construirBalanceado(arbol, arr, n);
    recorrerPreOrden(arbol);
    cout<<endl;

    return 0;
}
