#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;


int buscarCodigo(int arr[], int inicio, int final, int codigo) {
    if (inicio > final) return -1;
    if (arr[inicio] == codigo) return inicio;
    int medio = (inicio + final) / 2;
    if (arr[medio] == codigo) return medio;
    if (arr[inicio] <= arr[medio]) {
        if (arr[inicio] <= codigo and codigo <= arr[medio]) {
            return buscarCodigo(arr, inicio, medio, codigo);
        } else {
            return buscarCodigo(arr, medio + 1, final, codigo);
        }
    } else {
        if (arr[medio] <= codigo and codigo <= arr[final]) {
            return buscarCodigo(arr, medio + 1, final, codigo);
        } else {
            return buscarCodigo(arr, inicio, medio, codigo);
        }
    }
}


int main() {
    int arr[] = {
        300, 350, 400, 450, 500, 550,
        600, 650, 100, 145, 190, 235, 280
    };
    int n = sizeof(arr) / sizeof(arr[0]);

    int pos = buscarCodigo(arr, 0, n - 1, 450);
    cout << "Posicion inicial original: " << pos << endl;
    cout << "Temperatura minima: " << arr[pos] << endl;
    return 0;
}
