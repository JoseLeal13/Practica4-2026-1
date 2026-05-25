#ifndef OPERADOR_H
#define OPERADOR_H

#include "Red.h"
#include <string>

class Operador {
private:
    Red& redMonitoreada; // El operador mantiene una referencia a la red que administra

public:
    // El constructor requiere la red para poder auditarla
    Operador(Red& red);

    // Regla 1: Validar si un enlace es viable antes de agregarlo o modificarlo
    bool validarNuevoEnlace(const std::string& origen, const std::string& destino, int costo);

    // Regla 2: Validar si es seguro eliminar un enlace sin dejar nodos totalmente aislados
    bool validarEliminacionEnlace(const std::string& origen, const std::string& destino);

    // Regla 3: Validar si es seguro eliminar un enrutador completo
    bool validarEliminacionEnrutador(const std::string& nombre);
};

#endif // OPERADOR_H
