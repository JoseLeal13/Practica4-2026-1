#ifndef RED_H
#define RED_H

#include "Enrutador.h"
#include <string>
#include <vector>

class Red {
private:
    std::vector<Enrutador> enrutadores;

    // Método auxiliar privado para buscar el índice de un enrutador en el vector
    int obtenerIndice(std::string nombre);

public:
    Red() = default;

    void agregarEnrutador(std::string nombre);
    void eliminarEnrutador(std::string nombre);
    void agregarEnlace(std::string origen, std::string destino, int costo);
    void eliminarEnlace(std::string origen, std::string destino);

    void calcularRutasYActualizar();
    void obtenerMejorCamino(std::string origen, std::string destino);
    void cargarDesdeArchivo(std::string rutaArchivo);
    void mostrarTablasRed();

    int obtenerIndicePublico(std::string nombre) { return obtenerIndice(nombre); }
    const std::vector<Enrutador>& getEnrutadores() const { return enrutadores; }

    void guardarEnArchivo(std::string rutaArchivo);
};

#endif // RED_H
