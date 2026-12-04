#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;

//imprime una etapa: nombre, cantidad N y los numeros separados por espacio
void imprimirEtapa(const char nombre[], int arreglo[], int n) {
    cout << nombre << ":" << endl;
    cout << "N = " << n << endl;
    for (int i = 0; i < n; i++) {
        if (i > 0) cout << " "; // evita el espacio sobrante al final
        cout << arreglo[i];
    }
    cout << endl;
}

//imprime el caso completo con sus tres etapas
void imprimirCaso(int numeroCaso, int triaje[], int nT, int general[], int nG,
                  int especialista[], int nE) {
    cout << "Caso " << numeroCaso << ":" << endl;
    imprimirEtapa("Triaje", triaje, nT);
    imprimirEtapa("Consulta General", general, nG);
    imprimirEtapa("Consulta Especialista", especialista, nE);
}

int buscarFaltante(int A[], int B[], int nB, int inicio, int final) {
    if (inicio == final) return A[inicio];
    int medio = (inicio + final) / 2;
    if (medio < nB and A[medio] == B[medio]) {
        return buscarFaltante(A, B, nB, medio + 1, final); //descarta mitad izquierda
    } else {
        return buscarFaltante(A, B, nB, inicio, medio); //descarta mitad derecha
    }
}

void determinarAbandono(int triaje[], int nT, int general[], int nG, int especialista[], int nE) {
    int paciente;
    if (nG == nT) {
        paciente = buscarFaltante(general, especialista, nE, 0, nG - 1);
        cout << "Paciente: " << paciente << endl;
        cout << "Abandono despues de Consulta General" << endl;
    } else {
        paciente = buscarFaltante(triaje, general, nG, 0, nT - 1);
        cout << "Paciente: " << paciente << endl;
        cout << "Abandono despues de Triaje" << endl;
    }
}

int main() {
    //hardcode del caso 1
    int triaje[] = {101, 102, 103, 104, 105, 106};
    int general[] = {101, 102, 104, 105, 106};
    int especialista[] = {101, 102, 104, 105, 106};
    //defino las longitudes de cada arreglo para saber la etapa donde se abandono
    int nT = sizeof(triaje) / sizeof(triaje[0]);
    int nG = sizeof(general) / sizeof(general[0]);
    int nE = sizeof(especialista) / sizeof(especialista[0]);
    //impresion
    imprimirCaso(1, triaje, nT, general, nG, especialista, nE);

    determinarAbandono(triaje, nT, general, nG, especialista, nE);

    return 0;
}
