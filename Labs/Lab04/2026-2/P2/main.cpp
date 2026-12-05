#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;
#include "Satelite.h"

void mezclarPorDistancia(struct Satelite satelite[], struct Satelite aux[], int inicio, int medio, int final) {
    int i = inicio, j = medio + 1, k = inicio;

    while (i <= medio and j <= final) {
        if (satelite[i].distancia < satelite[j].distancia) {
            aux[k++] = satelite[i++];
        } else {
            aux[k++] = satelite[j++];
        }
    }

    while (i <= medio) aux[k++] = satelite[i++];
    while (j <= final) aux[k++] = satelite[j++];

    for (k = inicio; k <= final; k++)
        satelite[k] = aux[k];
}

void ordenarPorDistancia(struct Satelite satelite[], struct Satelite aux[], int inicio, int final) {
    if (inicio >= final) return;
    int medio = (inicio + final) / 2;
    ordenarPorDistancia(satelite, aux, inicio, medio);
    ordenarPorDistancia(satelite, aux, medio + 1, final);
    mezclarPorDistancia(satelite, aux, inicio, medio, final);
}

void imprimir(struct Satelite satelite[], int n) {
    cout << "Sat  Dist  Det  Indice" << endl;
    for (int i = 0; i < n; i++) {
        cout << " " << satelite[i].id << "    " << satelite[i].distancia << "     "
                << satelite[i].nivelDeDeterioro << "     " << satelite[i].indice << endl;
    }
}

void mezclarContando(struct Satelite satelite[], struct Satelite aux[], int inicio, int medio, int final) {
    int i = inicio, j = medio + 1, k = inicio;
    int menores = 0;

    while (i <= medio and j <= final) {
        if (satelite[i].nivelDeDeterioro < satelite[j].nivelDeDeterioro) {
            aux[k++] = satelite[i++];
            menores++;
        } else {
            satelite[j].indice += menores;
            aux[k++] = satelite[j++];
        }
    }

    while (i <= medio) aux[k++] = satelite[i++];
    while (j <= final) {
        satelite[j].indice += menores;
        aux[k++] = satelite[j++];
    }

    for (k = inicio; k <= final; k++)
        satelite[k] = aux[k];
}

void contarIndices(struct Satelite satelite[], struct Satelite aux[], int inicio, int final) {
    if (inicio >= final) return;
    int medio = (inicio + final) / 2;
    contarIndices(satelite, aux, inicio, medio);
    contarIndices(satelite, aux, medio + 1, final);
    mezclarContando(satelite, aux, inicio, medio, final);
}

int main() {
    struct Satelite satelite[] = {
        {'A', 1, 1, 0},
        {'B', 3, 3, 0},
        {'C', 2, 4, 0},
        {'D', 4, 5, 0},
        {'E', 5, 2, 0}
    };
    struct Satelite aux[100];


    int n = sizeof(satelite) / sizeof(satelite[0]);
    imprimir(satelite, n);
    ordenarPorDistancia(satelite, aux, 0, n - 1);
    imprimir(satelite, n);
    contarIndices(satelite, aux, 0, n - 1);
    imprimir(satelite, n);


    return 0;
}
