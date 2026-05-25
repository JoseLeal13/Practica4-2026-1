#include "Enrutador.h"
#include <iostream>
#include <climits>

Enrutador::Enrutador() : nombre("") {}

Enrutador::Enrutador(std::string nom) : nombre(nom) {}

std::string Enrutador::getNombre() const {
    return nombre;
}

const std::vector<std::string>& Enrutador::getVecinos() const {
    return vecinos;
}

const std::vector<int>& Enrutador::getCostosEnlaces() const {
    return costosEnlaces;
}

void Enrutador::agregarVecino(std::string vecino, int costo) {
    for (size_t i = 0; i < vecinos.size(); ++i) {
        if (vecinos[i] == vecino) {
            costosEnlaces[i] = costo; // Si ya existía el enlace, se actualiza el costo
            return;
        }
    }
    vecinos.push_back(vecino);
    costosEnlaces.push_back(costo);
}

void Enrutador::eliminarVecino(std::string vecino) {
    for (size_t i = 0; i < vecinos.size(); ++i) {
        if (vecinos[i] == vecino) {
            vecinos.erase(vecinos.begin() + i);
            costosEnlaces.erase(costosEnlaces.begin() + i);
            return;
        }
    }
}

void Enrutador::actualizarTabla(const std::vector<int>& nuevaTabla) {
    tablaCostos = nuevaTabla;
}

void Enrutador::imprimirTabla(const std::vector<Enrutador>& todosLosEnrutadores) const {
    std::cout << "Tabla de costos de [" << nombre << "]:\n";
    for (size_t i = 0; i < tablaCostos.size(); ++i) {
        std::cout << "  Hacia " << todosLosEnrutadores[i].getNombre() << " -> Costo: ";
        if (tablaCostos[i] == INT_MAX) {
            std::cout << "INF (Inalcanzable)\n";
        } else {
            std::cout << tablaCostos[i] << "\n";
        }
    }
}
