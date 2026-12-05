#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;

int buscarIndice(int arr[][2], int inicio, int final) {
    if (inicio == final) return inicio;
    int medio = (inicio + final) / 2;
    if (arr[medio][0] < arr[final][0]) {
        return buscarIndice(arr, inicio, medio);
    }
    return buscarIndice(arr, medio + 1, final);
}

int maximo(int a, int b) {
    if (a > b) return a;
    return b;
}

int maxTramo(int arr[], int inicio, int final) {
    if (inicio == final) return arr[inicio];

    int medio = (inicio + final) / 2;
    int izq = maxTramo(arr, inicio, medio);
    int der = maxTramo(arr, medio + 1, final);

    int suma = 0;
    int mejorIzq = INT_MIN;
    for (int i = medio; i >= inicio; i--) {
        suma += arr[i];
        mejorIzq = maximo(mejorIzq, suma);
    }

    suma = 0;
    int mejorDer = INT_MIN;
    for (int i = medio + 1; i <= final; i++) {
        suma += arr[i];
        mejorDer = maximo(mejorDer, suma);
    }

    int cruce = mejorIzq + mejorDer;
    return maximo(maximo(izq, der), cruce);
}

int main() {
    //cada fila es {idActividad, riesgo}
    int arr[][2] = {
        {50, 4}, {60, -1},
        {70, 3}, {80, -2},
        {10, -4}, {20, 5},
        {30, 1}, {40, -2}
    };
    int n = sizeof(arr) / sizeof(arr[0]);

    int pos = buscarIndice(arr, 0, n - 1);

    //desrotamos el arreglo
    int nuevoArray[100];
    for (int k = 0; k < n; k++) {
        nuevoArray[k] = arr[(pos + k) % n][1];
    }
    int mejor = maxTramo(nuevoArray, 0, n - 1);

    cout << "Posicion inicial original: " << pos << endl;
    cout << "Maxima acumulacion de riesgo en un intervalo continuo: " << mejor << endl;
    return 0;
}
