#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;

int contarCruzadas(int arr[], int aux[], int inicio, int medio, int final) {
    int i = inicio;
    int j = medio + 1;
    int k = inicio;
    int inversiones=0;

    while (i <= medio and j <= final) {
        if (arr[i] <= arr[j]) {
            aux[k++] = arr[i++];
        } else {
            aux[k++] = arr[j++];
            inversiones += medio - i + 1;

        }
    }
    while (i <= medio) aux[k++] = arr[i++];
    while (j <= final) aux[k++] = arr[j++];

    for (k = inicio; k <= final; k++) {
        arr[k] = aux[k];
    }
    return inversiones;
}

int contarInversiones(int arr[], int aux[], int inicio, int final) {
    if (inicio >= final) return 0;
    int medio = (inicio + final) / 2;
    int inv = contarInversiones(arr, aux, inicio, medio);
    inv += contarInversiones(arr, aux, medio + 1, final);
    inv += contarCruzadas(arr, aux, inicio, medio, final);
    return inv;
}

int main() {
    int arr[] = {10, 12, 14, 13, 11, 15};
    int n = sizeof(arr) / sizeof(arr[0]);
    int aux[100];

    cout << "Existen: " << contarInversiones(arr, aux, 0, n - 1) << " pares anomalos" << endl;
    return 0;
}
