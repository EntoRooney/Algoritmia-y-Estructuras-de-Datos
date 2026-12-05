#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;
#include "BibliotecaCola/ElementoCola.h"
#include "BibliotecaCola/NodoCola.h"
#include "BibliotecaCola/Cola.h"
#include "BibliotecaCola/funcionesCola.h"

void invertirRecursivo(struct Cola &cola, int k) {
    //caso base: ya se sacaron los k elementos
    if (k==0) return;

    //se guarda la pila de llamadas
    int x = desencolar(cola).numero;
    invertirRecursivo(cola,k-1);
    encolar(cola,{x});
    //al regresar, entran en orden inverso
}

void invertirPrimeros(struct Cola &cola, int k) {
    int n = cola.longitud;
    invertirRecursivo(cola, k);
    for (int i = 0; i < n - k; i++) {
        //mover los no invertidos al final
        encolar(cola, desencolar(cola));
    }
}

int main() {
    struct Cola cola;
    construir(cola);
    for (int i = 1; i <= 5; i++) {
        encolar(cola, {i});
    }
    int k = 3;
    cout << "Antes: ";
    imprimir(cola);
    invertirPrimeros(cola, k);
    cout << "Despues: ";
    imprimir(cola);
    return 0;
}
