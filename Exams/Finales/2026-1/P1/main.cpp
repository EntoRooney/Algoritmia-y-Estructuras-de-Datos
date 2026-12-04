#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;

#include "BibliotecaCola/ElementoCola.h"
#include "BibliotecaCola/NodoCola.h"
#include "BibliotecaCola/Cola.h"
#include "BibliotecaCola/funcionesCola.h"

//devuelve true si a debe atendese antes que b
bool tienePrioridad(const struct ElementoCola &a, const struct ElementoCola &b) {
    if (a.gravedad != b.gravedad) return a.gravedad > b.gravedad;
    if (a.edad != b.edad) return a.edad < b.edad;
    return a.horaLlegada < b.horaLlegada;
}

void encolarConPrioridad(const struct ElementoCola &elemento,
                         struct Cola &cola) {
    struct Cola colaAux;
    construir(colaAux);

    bool insertado = false;

    while (not esColaVacia(cola)) {
        struct ElementoCola actual = desencolar(cola);
        if (not insertado and tienePrioridad(elemento, actual)) {
            encolar(colaAux, elemento); //el nuevo va antes del primero de menor prioridad
            insertado = true;
        }
        encolar(colaAux, actual);
    }
    if (not insertado) {
        //el nuevo tiene la menor prioridad: va al final
        encolar(colaAux, elemento);
    }
    //devolvemos todo a la cola original (aux se queda vacia)
    while (not esColaVacia(colaAux)) {
        encolar(cola, desencolar(colaAux));
    }
}

// recorre la cola sin modificarla e imprime el orden de atencion
void imprimirOrdenAtencion(const struct Cola &cola) {
    cout << "Orden de atencion " << string(40, '=') << endl;
    int turno = 1;
    for (struct NodoCola *p = cola.inicio; p != nullptr; p = p->siguiente, turno++) {
        cout << "Turno " << turno << ": Ticket #" << p->elemento.ticket
                << " [Gravedad=" << p->elemento.gravedad
                << ", Edad=" << p->elemento.edad
                << ", Llego=" << p->elemento.horaLlegada << "]" << endl;
    }
}


int main() {
    //construimos la cola
    struct Cola cola;
    construir(cola);

    //ingresamos los elementos
    struct ElementoCola tickets[7] = {
        {101, 5, 40, 800},
        {102, 9, 25, 801},
        {103, 9, 60, 810},
        {104, 9, 8, 811},
        {105, 6, 30, 820},
        {106, 6, 30, 821},
        {107, 6, 30, 822}
    };

    for (int i = 0; i < 7; i++) {
        encolarConPrioridad(tickets[i], cola);
    }

    imprimirOrdenAtencion(cola);
    return 0;
}
