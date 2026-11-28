#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;
#include "BIbliotecaArbolBinarioBusqueda/ElementoArbolBinarioBusqueda.h"
#include "BIbliotecaArbolBinarioBusqueda/NodoArbolBinarioBusqueda.h"
#include "BIbliotecaArbolBinarioBusqueda/ArbolBinarioBusqueda.h"
#include "BIbliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.h"

#include "BibliotecaPila/ElementoPila.h"
#include "BibliotecaPila/NodoPila.h"
#include "BibliotecaPila/Pila.h"
#include "BibliotecaPila/funcionesPila.h"

struct NodoArbolBinarioBusqueda *buscaNodo(const ArbolBinarioBusqueda &arbol, int fecha) {
    struct NodoArbolBinarioBusqueda *parbol = arbol.raiz;

    while (parbol != nullptr) {
        if (parbol->elemento.fecha == fecha) {
            return parbol;
        } else if (parbol->elemento.fecha < fecha) {
            parbol = parbol->derecha;
        } else {
            parbol = parbol->izquierda;
        }
    }
    return nullptr;
}

void preOrdenIterativo(const ArbolBinarioBusqueda &arbol) {
    if (esArbolVacio(arbol)) return;

    struct Pila pila;
    construir(pila);
    apilar(pila, {arbol.raiz->elemento.fecha});

    while (not esPilaVacia(pila)) {
        struct ElementoPila aux = desapilar(pila);
        struct NodoArbolBinarioBusqueda *parbol = buscaNodo(arbol, aux.fecha);

        imprimirNodo(parbol);

        if (parbol->derecha != nullptr) {
            apilar(pila, {parbol->derecha->elemento.fecha});
        }
        if (parbol->izquierda != nullptr) {
            apilar(pila, {parbol->izquierda->elemento.fecha});
        }
    }
    destruir(pila);
}

void insertarIterativo(struct ArbolBinarioBusqueda &arbol,
                       const struct ElementoArbolBinarioBusqueda &elemento) {
    struct NodoArbolBinarioBusqueda *parbol = arbol.raiz;
    struct NodoArbolBinarioBusqueda *padre = nullptr;

    while (parbol != nullptr) {
        padre = parbol;
        if (elemento.fecha < parbol->elemento.fecha) {
            parbol = parbol->izquierda;
        } else if (elemento.fecha > parbol->elemento.fecha) {
            parbol = parbol->derecha;
        } else {
            cout << "El lote " << elemento.fecha << " ya existe" << endl;
            return;
        }
    }

    struct NodoArbolBinarioBusqueda *nuevo;
    plantarNodoArbolBinario(nuevo, nullptr, elemento, nullptr);

    if (padre == nullptr) {
        arbol.raiz = nuevo;
    } else if (elemento.fecha < padre->elemento.fecha) {
        padre->izquierda = nuevo;
    } else {
        padre->derecha = nuevo;
    }
}

void despachar(struct ArbolBinarioBusqueda &arbol, int pedido) {
    while (pedido > 0 and not esArbolVacio(arbol)) {
        struct NodoArbolBinarioBusqueda *parbol = arbol.raiz;
        struct NodoArbolBinarioBusqueda *padre = nullptr;

        //bajo hasta el lote menor fecha
        while (parbol->izquierda != nullptr) {
            padre = parbol;
            parbol = parbol->izquierda;
        }

        if (parbol->elemento.cantidad > pedido) {
            //el lote alcanza: solo le resto el pedido
            parbol->elemento.cantidad -= pedido;
            pedido = 0;
        } else {
            //el lote se agota: lo elimino y sigo con el siguiente
            pedido -= parbol->elemento.cantidad;
            if (padre == nullptr) {
                arbol.raiz = parbol->derecha;
            } else {
                padre->izquierda = parbol->derecha;
            }
            delete parbol;
        }
    }
    if (pedido > 0) {
        cout << "No se logro despachar " << pedido << " unidades" << endl;
    }
}


int main() {
    struct ArbolBinarioBusqueda arbol;
    construir(arbol);

    insertarIterativo(arbol, {20220815, 40});
    insertarIterativo(arbol, {20220710, 50});
    insertarIterativo(arbol, {20220720, 50});
    insertarIterativo(arbol, {20220630, 50});
    insertarIterativo(arbol, {20220624, 40});
    insertarIterativo(arbol, {20220615, 40});
    insertarIterativo(arbol, {20220618, 40});
    insertarIterativo(arbol, {20220930, 30});
    insertarIterativo(arbol, {20220720, 99});

    cout << "Preorden de los lotes: " << endl;
    preOrdenIterativo(arbol);
    cout << endl;


    int n, unidades;
    cout << "Ingrese la cantidad de solicitudes de despacho: ";
    cin >> n;

    for (int i = 1; i <= n; i++) {
        cout << "Ingrese la cantidad de unidades para el despacho " << i << ": ";
        cin >> unidades;
        despachar(arbol, unidades);
        cout << "Luego del despacho " << i << ": ";
        preOrdenIterativo(arbol);
        cout << endl;
    }

    return 0;
}
