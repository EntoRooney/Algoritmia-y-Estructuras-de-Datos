#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;
#include "BibliotecaCola/Cola.h"
#include "BibliotecaCola/funcionesCola.h"
#include "BibliotecaArbolBinarioBusqueda/ArbolBinarioBusqueda.h"
#include "BibliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.h"

void reconstruirABB(int amplitud[], int n, struct ArbolBinarioBusqueda &arbol) {
    construir(arbol);
    if (n == 0) return;

    struct ElementoArbolBinarioBusqueda nuevo;
    nuevo.numero = amplitud[0];
    plantarNodoArbolBinario(arbol.raiz, nullptr, nuevo, nullptr);

    struct Cola cola;
    construir(cola);
    struct ElementoCola e;
    e.codigo = amplitud[0];
    encolar(cola, e);

    int i = 1;
    while (i < n and not esColaVacia(cola)) {
        int clave = desencolar(cola).codigo;

        //bajada iterativa hasta el nodo "clave" guardando su rango
        int limInf = INT_MIN, limSup = INT_MAX;

        struct NodoArbolBinarioBusqueda *p = arbol.raiz;
        while (p->elemento.numero != clave) {
            if (clave < p->elemento.numero) {
                limSup = p->elemento.numero;
                p = p->izquierda;
            } else {
                limInf = p->elemento.numero;
                p = p->derecha;
            }
        }
        //hijo izquierdo: el dato cae entre limInf y clave
        if (i < n and amplitud[i] > limInf and amplitud[i] < clave) {
            nuevo.numero = amplitud[i];
            plantarNodoArbolBinario(p->izquierda, nullptr, nuevo, nullptr);
            e.codigo = amplitud[i];
            encolar(cola, e);
            i++;
        }
        //hijo derecho: el dato cae entre clave y limSup
        if (i < n and amplitud[i] > clave and amplitud[i] < limSup) {
            nuevo.numero = amplitud[i];
            plantarNodoArbolBinario(p->derecha, nullptr, nuevo, nullptr);
            e.codigo = amplitud[i];
            encolar(cola, e);
            i++;
        }
    }
    while (not esColaVacia(cola)) //vacio lo que haya quedado pendiente
        desencolar(cola);
}

//verificacion: recorrido por amplitud iterativo usando una cola de nodos

void imprimirAmplitud(const struct ArbolBinarioBusqueda &arbol) {
    cout << "Amplitud: " << endl;
    if (esArbolVacio(arbol)) return;

    struct Cola cola;
    construir(cola);
    struct ElementoCola e;
    e.nodo = arbol.raiz;
    encolar(cola, e);

    while (not esColaVacia(cola)) {
        struct NodoArbolBinarioBusqueda *p = desencolar(cola).nodo;
        cout << p->elemento.numero << " ";
        if (not esNodoVacio(p->izquierda)) {
            e.nodo = p->izquierda;
            encolar(cola, e);
        }
        if (not esNodoVacio(p->derecha)) {
            e.nodo = p->derecha;
            encolar(cola, e);
        }
    }
    cout << endl;
}

int main() {
    int n, amplitud[100];

    cout << "Ingreso: n=";
    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> amplitud[i];
    }

    struct ArbolBinarioBusqueda arbol;
    reconstruirABB(amplitud, n, arbol);
    imprimirAmplitud(arbol);
    return 0;
}
