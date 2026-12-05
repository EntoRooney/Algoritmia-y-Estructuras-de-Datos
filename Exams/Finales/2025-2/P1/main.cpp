#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;

int buscarCaries(int arr[], int inicio, int final, int limite) {
    if (inicio > final) return -1; //caso base: rango vacio, no hay caries aqui
    int medio = (inicio + final) / 2;
    if (arr[medio] < limite) {
        int izquierda = buscarCaries(arr, inicio, medio - 1, limite);
        if (izquierda == -1) return medio;
        return izquierda;
    }
    return buscarCaries(arr, medio + 1, final, limite);
}

int main() {
    int arr[] = {98, 95, 93, 90, 72, 60, 55, 50};
    int n = sizeof(arr) / sizeof(arr[0]);
    int T = 80;
    int pos = buscarCaries(arr, 0, n - 1, T);

    if (pos == -1) {
        cout << "No se detecta caries clinica." << endl;
    } else {
        cout << "Primera zona con caries clinica detectada en la posicion " << pos << endl;
        cout << "Densidad Registrada: " << arr[pos] << endl;
    }
    return 0;
}