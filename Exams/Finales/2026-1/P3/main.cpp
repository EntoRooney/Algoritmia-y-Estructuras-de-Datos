#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;

int fusionar(int arr[], int aux[], int inicio, int medio, int final) {
    int i = inicio, j = medio + 1, k = inicio;
    int inversiones = 0;

    while (i <= medio and j <= final) {
        if (arr[i] <= arr[j]) {
            aux[k++] = arr[i++];
        } else {
            aux[k++] = arr[j++];
            inversiones += medio - i + 1; // A[i..mid] son todos mayores que A[j]
        }
    }
    while (i <= medio) aux[k++] = arr[i++]; // sobrantes de la izquierda
    while (j <= final) aux[k++] = arr[j++]; // sobrantes de la derecha

    for (k = inicio; k <= final; k++) // copiar de vuelta, ya ordenado
        arr[k] = aux[k];
    return inversiones;
}

int contarInversiones(int arr[], int aux[], int inicio, int final) {
    if (inicio >= final) return 0; //Caso base
    int medio = (inicio + final) / 2;
    int inv = contarInversiones(arr, aux, inicio, medio); //mitad izquierda
    inv += contarInversiones(arr, aux, medio + 1, final); //mitad derecha
    inv += fusionar(arr, aux, inicio, medio, final); //inversiones cruzadas
    return inv;
}

int main() {
    //defino los arrays que usare
    int arr[] = {1, 2, 3, 4, 2, 1};
    int aux[100]{};
    int n = sizeof(arr) / sizeof(arr[0]);
    //llamo a las funciones
    cout << "Cantidad de inversiones: " << contarInversiones(arr, aux, 0, n - 1) << endl;
    return 0;
}
