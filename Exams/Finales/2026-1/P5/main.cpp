#include <cstring>
#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;
#include "BibliotecaArbolBinarioBusqueda/ElementoArbolBinarioBusqueda.h"
#include "BibliotecaArbolBinarioBusqueda/NodoArbolBinarioBusqueda.h"
#include "BibliotecaArbolBinarioBusqueda/ArbolBinarioBusqueda.h"
#include "BibliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.h"

int autocompletar(const struct NodoArbolBinarioBusqueda *nodo, const char prefijo[]) {
    if (esNodoVacio(nodo)) return 0;
    int cantidad = 0;
    int cmp = strncmp(nodo->elemento.espanol, prefijo, strlen(prefijo));
    //strncmp compara dos cadenas hasta el n en nuestro caso el strlen del prefijo

    if (cmp >= 0)
        //el nodo esta despues del prefijo -> solo puede haber coincidencias a la izquierda
        cantidad += autocompletar(nodo->izquierda, prefijo);
    if (cmp == 0) {
        //el nodo coincide -> se imprime y se revisan ambos
        cout << nodo->elemento.espanol << " -> " << nodo->elemento.ingles << " | "
                << nodo->elemento.frances << " | " << nodo->elemento.portugues << endl;
        cantidad++;
    }
    if (cmp <= 0)
        //el nodo esta antes del prefijo -> solo puede haber coincidencias a la derecha
        cantidad += autocompletar(nodo->derecha, prefijo);
    //devolvemos la cantidad de palabras encontradas
    return cantidad;
}
//simplemento pasamos a minusculas porque el corpus esta en minuscula
void aMinuscula(char palabra[]) {
    for (int i = 0; palabra[i] != '\0'; i++) {
        if (palabra[i] >= 'A' and palabra[i] <= 'Z')
            palabra[i] = palabra[i] + ('a' - 'A');
    }
}

void insertarRecursivo(struct NodoArbolBinarioBusqueda *&raiz, const struct ElementoArbolBinarioBusqueda &elemento) {
    if (esNodoVacio(raiz))
        plantarNodoArbolBinario(raiz, nullptr, elemento, nullptr);
    else if (strcmp(elemento.espanol, raiz->elemento.espanol) < 0)
        insertarRecursivo(raiz->izquierda, elemento);
    else if (strcmp(elemento.espanol, raiz->elemento.espanol) > 0)
        insertarRecursivo(raiz->derecha, elemento);
    else
        cout << "La palabra " << elemento.espanol << "Ya se encuentra en el arbol" << endl;
}

void insertar(struct ArbolBinarioBusqueda &arbol, const struct ElementoArbolBinarioBusqueda &elemento) {
    insertarRecursivo(arbol.raiz, elemento);
}

int main() {
    ifstream esp("spanish.txt"), ing("english.txt"), fra("french.txt"), por("portuguese.txt");
    if (not esp or not ing or not fra or not por) {
        cout << "No se pudo abrir alguno de los archivos" << endl;
        return 1;
    }
    struct ArbolBinarioBusqueda arbol;
    construir(arbol);


    struct ElementoArbolBinarioBusqueda elemento;
    while (esp >> elemento.espanol and ing >> elemento.ingles and fra >> elemento.frances
           and por >> elemento.portugues) {
        insertar(arbol, elemento);
    }

    char prefijo[50];
    cout << "Input: ";
    cin >> prefijo;
    aMinuscula(prefijo);

    cout << "Output: " << endl;
    if (autocompletar(arbol.raiz, prefijo) == 0)
        cout << "No hay palabras con ese prefijo" << endl;
    return 0;
}
