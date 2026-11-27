#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;
//bibliotecas de ABB
#include "BibliotecaArbolBinarioBusqueda/ElementoArbolBinarioBusqueda.h"
#include "BibliotecaArbolBinarioBusqueda/NodoArbolBinarioBusqueda.h"
#include "BibliotecaArbolBinarioBusqueda/ArbolBinarioBusqueda.h"
#include "BibliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.h"

//bibliotecas de pilas
#include "BibliotecaPila/ElementoPila.h"
#include "BibliotecaPila/NodoPila.h"
#include "BibliotecaPila/Pila.h"
#include "BibliotecaPila/funcionesPila.h"

void intercambiar(struct Pila &a, struct Pila &b) {
    struct Pila temp = a;
    a = b;
    b = temp;
}


void zigZagOrder(const struct ArbolBinarioBusqueda &arbol) {
    if (esArbolVacio(arbol)) return;

    struct Pila actual;
    construir(actual);

    struct Pila siguiente;
    construir(siguiente);

    bool izqADer = true;
    int nivel = 1;

    if (not esArbolVacio(arbol)) {
        apilar(actual, arbol.raiz);
    }

    while (not esPilaVacia(actual)) {
        cout << "Nivel " << nivel << ": ";

        while (not esPilaVacia(actual)) {
            struct NodoArbolBinarioBusqueda *nodo = desapilar(actual);
            cout << nodo->elemento.numero << " ";
            if (izqADer) {
                if (nodo->izquierda) {
                    apilar(siguiente, nodo->izquierda);
                }
                if (nodo->derecha) {
                    apilar(siguiente, nodo->derecha);
                }
            } else {
                if (nodo->derecha) {
                    apilar(siguiente, nodo->derecha);
                }
                if (nodo->izquierda) {
                    apilar(siguiente, nodo->izquierda);
                }
            }
        }
        cout << endl;
        intercambiar(actual, siguiente);
        izqADer = not izqADer;
        nivel++;
    }
    destruir(actual);
    destruir(siguiente);
}

int main() {
    struct ArbolBinarioBusqueda arbol;
    construir(arbol);

    insertar(arbol, {9});
    insertar(arbol, {4});
    insertar(arbol, {14});
    insertar(arbol, {1});
    insertar(arbol, {6});
    insertar(arbol, {11});
    insertar(arbol, {16});
    insertar(arbol, {19});

    zigZagOrder(arbol);


    return 0;
}
