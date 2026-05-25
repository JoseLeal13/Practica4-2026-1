#ifndef ENRUTADOR_H
#define ENRUTADOR_H

#include <string>
#include <vector>

class Enrutador {
private:
    std::string nombre;
    std::vector<std::string> vecinos;       // Nombres de los vecinos conectados directos
    std::vector<int> costosEnlaces;    // Costo de conexión con cada vecino directo
    std::vector<int> tablaCostos;      // Costos mínimos calculados hacia toda la red

public:
    Enrutador();
    Enrutador(std::string nom);

    std::string getNombre() const;
    const std::vector<std::string>& getVecinos() const;
    const std::vector<int>& getCostosEnlaces() const;

    void agregarVecino(std::string vecino, int costo);
    void eliminarVecino(std::string vecino);
    void actualizarTabla(const std::vector<int>& nuevaTabla);
    void imprimirTabla(const std::vector<Enrutador>& todosLosEnrutadores) const;
};

#endif // ENRUTADOR_H
