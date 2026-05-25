#include "Operador.h"
#include <iostream>

Operador::Operador(Red& red) : redMonitoreada(red) {}

bool Operador::validarNuevoEnlace(const std::string& origen, const std::string& destino, int costo) {
    // Regla de negocio: En redes reales los costos/métricas deben ser mayores a cero
    if (costo <= 0) {
        std::cout << "[ERROR OPERADOR]: El costo del enlace debe ser estrictamente positivo (> 0).\n";
        return false;
    }
    if (origen == destino) {
        std::cout << "[ERROR OPERADOR]: No se permiten enlaces en bucle hacia el mismo enrutador.\n";
        return false;
    }
    return true;
}

bool Operador::validarEliminacionEnlace(const std::string& origen, const std::string& destino) {
    int idxOrigen = redMonitoreada.obtenerIndicePublico(origen);
    int idxDestino = redMonitoreada.obtenerIndicePublico(destino);

    if (idxOrigen == -1 || idxDestino == -1) {
        std::cout << "[ERROR OPERADOR]: Uno o ambos enrutadores no existen en la topologia.\n";
        return false;
    }

    // Regla de seguridad: Si el enrutador solo tiene ese vecino, se quedará aislado
    const auto& vecinosOrig = redMonitoreada.getEnrutadores()[idxOrigen].getVecinos();
    const auto& vecinosDest = redMonitoreada.getEnrutadores()[idxDestino].getVecinos();

    if (vecinosOrig.size() <= 1) {
        std::cout << "[ALERTA OPERADOR]: Operacion cancelada. Eliminar este enlace dejaria al enrutador ["
                  << origen << "] completamente aislado de la red.\n";
        return false;
    }
    if (vecinosDest.size() <= 1) {
        std::cout << "[ALERTA OPERADOR]: Operacion cancelada. Eliminar este enlace dejaria al enrutador ["
                  << destino << "] completamente aislado de la red.\n";
        return false;
    }

    return true;
}

bool Operador::validarEliminacionEnrutador(const std::string& nombre) {
    int idx = redMonitoreada.obtenerIndicePublico(nombre);
    if (idx == -1) {
        std::cout << "[ERROR OPERADOR]: El enrutador [" << nombre << "] no existe.\n";
        return false;
    }

    // Regla: No puedes eliminar el último nodo de la red
    if (redMonitoreada.getEnrutadores().size() <= 1) {
        std::cout << "[ERROR OPERADOR]: No se puede vaciar la red por completo. Debe quedar al menos un nodo central.\n";
        return false;
    }
    return true;
}

bool Operador::validarModificacionCosto(const std::string& origen, const std::string& destino, int nuevoCosto) {
    // Regla 1: El costo debe ser positivo
    if (nuevoCosto <= 0) {
        std::cout << "[ERROR OPERADOR]: El nuevo costo debe ser estrictamente positivo (> 0).\n";
        return false;
    }

    int idxOrigen = redMonitoreada.obtenerIndicePublico(origen);
    int idxDestino = redMonitoreada.obtenerIndicePublico(destino);

    // Regla 2: Los nodos deben existir
    if (idxOrigen == -1 || idxDestino == -1) {
        std::cout << "[ERROR OPERADOR]: Uno o ambos enrutadores no existen en la topologia.\n";
        return false;
    }

    // Regla 3: Verificar si realmente son vecinos actuales
    const auto& vecinos = redMonitoreada.getEnrutadores()[idxOrigen].getVecinos();
    bool existeEnlace = false;
    for (const auto& vecino : vecinos) {
        if (vecino == destino) {
            existeEnlace = true;
            break;
        }
    }

    if (!existeEnlace) {
        std::cout << "[ERROR OPERADOR]: No se puede modificar el costo porque NO existe un enlace directo entre ["
                  << origen << "] y [" << destino << "].\n";
        return false;
    }

    return true;
}
