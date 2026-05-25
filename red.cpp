#include "Red.h"
#include <iostream>
#include <fstream>
#include <climits>

int Red::obtenerIndice(std::string nombre) {
    for (size_t i = 0; i < enrutadores.size(); ++i) {
        if (enrutadores[i].getNombre() == nombre) return i;
    }
    return -1;
}

void Red::agregarEnrutador(std::string nombre) {
    if (obtenerIndice(nombre) == -1) {
        enrutadores.push_back(Enrutador(nombre));
    }
}

void Red::eliminarEnrutador(std::string nombre) {
    int idx = obtenerIndice(nombre);
    if (idx == -1) {
        std::cout << "El enrutador no existe.\n";
        return;
    }

    enrutadores.erase(enrutadores.begin() + idx);

    // Limpiar las referencias en los vecinos restantes
    for (auto& enrutador : enrutadores) {
        enrutador.eliminarVecino(nombre);
    }

    calcularRutasYActualizar();
}

void Red::agregarEnlace(std::string origen, std::string destino, int costo) {
    agregarEnrutador(origen);
    agregarEnrutador(destino);

    int u = obtenerIndice(origen);
    int v = obtenerIndice(destino);

    enrutadores[u].agregarVecino(destino, costo);
    enrutadores[v].agregarVecino(origen, costo); // Red no dirigida (bidireccional)

    calcularRutasYActualizar();
}

void Red::eliminarEnlace(std::string origen, std::string destino) {
    int u = obtenerIndice(origen);
    int v = obtenerIndice(destino);

    if (u != -1) enrutadores[u].eliminarVecino(destino);
    if (v != -1) enrutadores[v].eliminarVecino(origen);

    calcularRutasYActualizar();
}

void Red::calcularRutasYActualizar() {
    size_t n = enrutadores.size();

    for (size_t origen = 0; origen < n; ++origen) {
        std::vector<int> distancias(n, INT_MAX);
        std::vector<bool> visitados(n, false);

        distancias[origen] = 0;

        for (size_t i = 0; i < n; ++i) {
            int u = -1;
            int min_dist = INT_MAX;

            for (size_t j = 0; j < n; ++j) {
                if (!visitados[j] && distancias[j] < min_dist) {
                    min_dist = distancias[j];
                    u = j;
                }
            }

            if (u == -1) break;
            visitados[u] = true;

            const std::vector<std::string>& vecinosU = enrutadores[u].getVecinos();
            const std::vector<int>& costosU = enrutadores[u].getCostosEnlaces();

            for (size_t k = 0; k < vecinosU.size(); ++k) {
                int v = obtenerIndice(vecinosU[k]);
                int costoEnlace = costosU[k];

                if (v != -1 && !visitados[v]) {
                    if (distancias[u] + costoEnlace < distancias[v]) {
                        distancias[v] = distancias[u] + costoEnlace;
                    }
                }
            }
        }
        enrutadores[origen].actualizarTabla(distancias);
    }
}

void Red::obtenerMejorCamino(std::string origen, std::string destino) {
    int src = obtenerIndice(origen);
    int dest = obtenerIndice(destino);

    if (src == -1 || dest == -1) {
        std::cout << "Nodos de origen o destino no válidos.\n";
        return;
    }

    size_t n = enrutadores.size();
    std::vector<int> distancias(n, INT_MAX);
    std::vector<int> predecesores(n, -1);
    std::vector<bool> visitados(n, false);

    distancias[src] = 0;

    for (size_t i = 0; i < n; ++i) {
        int u = -1;
        int min_dist = INT_MAX;
        for (size_t j = 0; j < n; ++j) {
            if (!visitados[j] && distancias[j] < min_dist) {
                min_dist = distancias[j];
                u = j;
            }
        }
        if (u == -1 || u == dest) break;
        visitados[u] = true;

        const std::vector<std::string>& vecinosU = enrutadores[u].getVecinos();
        const std::vector<int>& costosU = enrutadores[u].getCostosEnlaces();

        for (size_t k = 0; k < vecinosU.size(); ++k) {
            int v = obtenerIndice(vecinosU[k]);
            int costoEnlace = costosU[k];

            if (v != -1 && !visitados[v]) {
                if (distancias[u] + costoEnlace < distancias[v]) {
                    distancias[v] = distancias[u] + costoEnlace;
                    predecesores[v] = u;
                }
            }
        }
    }

    if (distancias[dest] == INT_MAX) {
        std::cout << "No existe un camino disponible entre " << origen << " y " << destino << "\n";
        return;
    }

    std::vector<std::string> camino;
    int actual = dest;
    while (actual != -1) {
        camino.push_back(enrutadores[actual].getNombre());
        actual = predecesores[actual];
    }

    std::cout << "Camino: ";
    for (int i = camino.size() - 1; i >= 0; --i) {
        std::cout << camino[i];
        if (i > 0) std::cout << " -> ";
    }
    std::cout << "\nCosto Total: " << distancias[dest] << "\n";
}

void Red::cargarDesdeArchivo(std::string rutaArchivo) {
    std::ifstream archivo(rutaArchivo);
    if (!archivo.is_open()) {
        std::cout << "Error abriendo el archivo: " << rutaArchivo << "\n";
        return;
    }
    std::string orig, dest;
    int costo;
    while (archivo >> orig >> dest >> costo) {
        agregarEnlace(orig, dest, costo);
    }
    archivo.close();
    std::cout << "Red cargada dinámicamente desde el archivo.\n";
}

void Red::mostrarTablasRed() {
    for (const auto& enrutador : enrutadores) {
        enrutador.imprimirTabla(enrutadores);
        std::cout << "-----------------------\n";
    }
}

void Red::guardarEnArchivo(std::string rutaArchivo) {
    std::ofstream archivo(rutaArchivo);
    if (!archivo.is_open()) {
        std::cout << "[ERROR]: No se pudo abrir el archivo para guardar los datos.\n";
        return;
    }

    for (const auto& enrutador : enrutadores) {
        std::string origen = enrutador.getNombre();
        const auto& vecinos = enrutador.getVecinos();
        const auto& costos = enrutador.getCostosEnlaces();

        for (size_t i = 0; i < vecinos.size(); ++i) {
            std::string destino = vecinos[i];
            int costo = costos[i];

            // Para evitar duplicar el enlace bidireccional en el archivo de texto
            // (por ejemplo, guardar A->B y luego B->A), solo guardamos si origen < destino
            if (origen < destino) {
                archivo << origen << " " << destino << " " << costo << "\n";
            }
        }
    }

    archivo.close();
}
