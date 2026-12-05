#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;
#include "Incidente.h"

bool tieneMayorPrioridad(struct Incidente &incidenteA, struct Incidente &incidenteB) {
    if (incidenteA.nivelCriticidad != incidenteB.nivelCriticidad)
        return incidenteA.nivelCriticidad > incidenteB.nivelCriticidad;
    if (incidenteA.cantidadEquipos != incidenteB.cantidadEquipos)
        return incidenteA.cantidadEquipos > incidenteB.cantidadEquipos;
    if (incidenteA.horaDeDeteccion != incidenteB.horaDeDeteccion)
        return incidenteA.horaDeDeteccion < incidenteB.horaDeDeteccion;
}

int buscarMayorIncidente(struct Incidente *incidentes, int inicio, int final) {
    if (inicio == final) return inicio;
    int medio = (inicio + final) / 2;
    if (tieneMayorPrioridad(incidentes[medio], incidentes[final])) {
        return buscarMayorIncidente(incidentes, inicio, medio);
    }
    return buscarMayorIncidente(incidentes, medio + 1, final);
}

int main() {
    struct Incidente incidentes[] = {
        {105, 4, 8, 1030},
        {102, 3, 20, 800},
        {103, 5, 2, 845},
        {101, 5, 2, 900},
        {107, 4, 12, 940},
        {109, 4, 12, 1115},
    };

    int n = sizeof(incidentes) / sizeof(incidentes[0]);
    int pos = buscarMayorIncidente(incidentes, 0, n - 1);

    cout << "El incidente " << incidentes[pos].codigo << " es el mas critico y se encuentra en la pos " << pos << endl;
    return 0;
}
