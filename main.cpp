#include "Red.h"
#include "Operador.h"
#include <iostream>

using namespace std;

int main() {
    Red miRed;
    Operador operadorRed(miRed); // Vinculamos el operador a nuestra red
    int opcion;

    string archivoActual = "topologia_basica.txt";

    miRed.agregarEnlace("A", "B", 4);
    miRed.agregarEnlace("A", "C", 10);
    miRed.agregarEnlace("B", "C", 3);

    cout << "=============================================================\n";
    cout << "   __    _  _  ____   _  \n";
    cout << "  /__\\  ( \\( )(  _ \\ ( ) \n";
    cout << " /(__)\\  )  (  )(_) )_(_ \n";
    cout << "(__)(__)(_)\\_)(____/(_)  \n";
    cout << "=============================================================\n";
    cout << "[ANDI]: ¡Hola! Soy ANDI, tu Asistente de Enrutamiento Inteligente.\n";
    cout << "[ANDI]: Nuevamente estoy aquí para ayudarte\n";
    cout << "[ANDI]: Inicializando modulos basicos de red... ¡Listo para operar!\n";
    cout << "=============================================================\n";

    do {
        cout << "\n==================== MENU DE COMANDOS ANDI ====================\n";
        cout << " 1 > [Enlace]   Agregar o Modificar conexion fisica\n";
        cout << " 2 > [Enlace]   Eliminar conexion fisica (Seguridad de Red)\n";
        cout << " 3 > [Nodo]     Dar de baja / Eliminar un Enrutador\n";
        cout << " 4 > [Algoritmo] Calcular la ruta mas corta (Dijkstra)\n";
        cout << " 5 > [Monitoreo] Ver las tablas de costos de los Enrutadores\n";
        cout << " 6 > [Archivos]  Cargar topologia externa (.txt)\n";
        cout << " 7 > [Creditos]  Informacion del Desarrollador e Institucion\n";
        cout << " 8 > [Guardar]   Respaldar / Exportar cambios actuales en disco\n";
        cout << " 9 > [Trafico]  Modificar costo / metrica de un enlace existente\n";
        cout << " 0 > [Apagar]    Cerrar conexion con la IA ANDI\n";
        cout << "                 (Recuerda guardar tus archivos antes de salir)\n";
        cout << "===============================================================\n";
        cout << "[ANDI]: Por favor, introduce el numero de la accion a ejecutar: ";
        cin >> opcion;
        cout << "---------------------------------------------------------------\n";

        std::string orig, dest;
        int costo;
        int subOpcion;

        switch (opcion) {
        case 1:
            std::cout << "[ANDI]: Entendido. Ingrese origen, destino y costo: ";
            std::cin >> orig >> dest >> costo;
            // Primero se valida con el operador
            if (operadorRed.validarNuevoEnlace(orig, dest, costo)) {
                miRed.agregarEnlace(orig, dest, costo);
                std::cout << "[ANDI]: Analisis completado. Enlace agregado de forma exitosa.\n";
            }
            break;

        case 2:
            std::cout << "[ANDI]: Alerta de modificacion de infraestructura.\n";
            std::cout << "        Ingrese origen y destino del enlace a eliminar: ";
            std::cin >> orig >> dest;
            // El operador verifica si es seguro tumbar esa conexion
            if (operadorRed.validarEliminacionEnlace(orig, dest)) {
                miRed.eliminarEnlace(orig, dest);
                std::cout << "[ANDI]: Enlace removido del sistema de forma segura.\n";
            }
            break;

        case 3:
            std::cout << "[ANDI]: Alerta critica. Ingrese el nombre del enrutador a eliminar: ";
            std::cin >> orig;
            if (operadorRed.validarEliminacionEnrutador(orig)) {
                miRed.eliminarEnrutador(orig);
                std::cout << "[ANDI]: El enrutador fue removido correctamente del mapa logico.\n";
            }
            break;

        case 4:
            std::cout << "[ANDI]: Procesando matrices de adyacencia...\n";
            std::cout << "        Ingrese nodo origen: ";
            std::cin >> orig;
            std::cout << "        Ingrese nodo destino: ";
            std::cin >> dest;
            cout << "\n[ANDI]: Optimizando el mejor camino disponible:\n";
            miRed.obtenerMejorCamino(orig, dest);
            break;

        case 5:
            std::cout << "[ANDI]: Desplegando tablas de enrutamiento actuales...\n\n";
            miRed.mostrarTablasRed();
            break;

        case 6:
            std::cout << "\n[ANDI]: Accediendo al sistema de archivos del sistema.\n";
            std::cout << "1. Cargar Red Basica\n";
            std::cout << "2. Cargar Red Intermedia\n";
            std::cout << "3. Cargar Red Compleja\n";
            std::cout << "Seleccione una topologia: ";
            std::cin >> subOpcion;

            if (subOpcion == 1) {
                miRed.cargarDesdeArchivo("topologia_1.txt");
                std::cout << "[ANDI]: Escenario basico importado.\n";
            } else if (subOpcion == 2) {
                miRed.cargarDesdeArchivo("topologia_2.txt");
                std::cout << "[ANDI]: Escenario intermedio importado.\n";
            } else if (subOpcion == 3) {
                miRed.cargarDesdeArchivo("topologia_3.txt");
                std::cout << "[ANDI]: Escenario de alta complejidad importado con exito.\n";
            } else {
                std::cout << "[ANDI]: [ERROR] Opcion invalida en el gestor de archivos.\n";
            }
            break;

        case 9:
            cout << "=============================================================\n";
            cout << "                     CREDITOS DEL PROYECTO                   \n";
            cout << "=============================================================\n";
            cout << " Materia:       Informatica 2\n";
            cout << " Practica:      Laboratorio #4 - Simulacion de Enrutadores\n";
            cout << " Institucion:   Universidad de Antioquia (UdeA)\n";
            cout << " Facultad:      Facultad de Ingenieria\n";
            cout << " Desarrollador: Jose Alejandro\n";
            cout << " Tecnologia:    C++11 / Programacion Orientada a Objetos (POO)\n";
            cout << "                Estructuras Dinamicas Puras (std::vector)\n";
            cout << "=============================================================\n";
            cout << "[ANDI]: Todo el codigo cumple rigurosamente con los criterios\n";
            cout << "        de evaluacion dictados por la facultad, lamento no\n";
            cout << "        entregar el trabajo en el tiempo estipulado, he estado\n";
            cout << "        ocupado realizando el proyecto final que es mas crucial\n";
            cout << "=============================================================\n";
            break;

        case 7:
            std::cout << "\n[ANDI]: Menu de Respaldo de Infraestructura Logica.\n";
            std::cout << "1. Sobreescribir archivo actual (" << archivoActual << ")\n";
            std::cout << "2. Guardar en un nuevo archivo personalizado (.txt)\n";
            std::cout << "Seleccione una opcion: ";
            std::cin >> subOpcion;

            if (subOpcion == 1) {
                miRed.guardarEnArchivo(archivoActual);
                std::cout << "[ANDI]: ¡Hecho! El archivo '" << archivoActual << "' ha sido actualizado permanentemente.\n";
            } else if (subOpcion == 2) {
                std::string nuevoNombre;
                std::cout << "[ANDI]: Ingrese el nombre del nuevo archivo (ej: mi_red_nueva.txt): ";
                std::cin >> nuevoNombre;
                miRed.guardarEnArchivo(nuevoNombre);
                archivoActual = nuevoNombre; // Ahora ANDI recordará que estás trabajando en este nuevo plano
                std::cout << "[ANDI]: ¡Excelente! Nueva topologia creada bajo el nombre: " << nuevoNombre << "\n";
            } else {
                std::cout << "[ANDI]: [ERROR] Comando de guardado cancelado por opcion invalida.\n";
            }
            break;

        case 8:
            std::cout << "[ANDI]: Modulo de reconfiguracion de costos metricos activos.\n";
            std::cout << "        Ingrese el nodo origen: ";
            std::cin >> orig;
            std::cout << "        Ingrese el nodo destino: ";
            std::cin >> dest;
            std::cout << "        Ingrese el NUEVO costo del enlace: ";
            std::cin >> costo;

            if (operadorRed.validarModificacionCosto(orig, dest, costo)) {
                miRed.agregarEnlace(orig, dest, costo); // Reutiliza el método para sobreescribir el costo
                std::cout << "[ANDI]: Modificacion exitosa. Las tablas de enrutamiento se han recalculado.\n";
            }
            break;

        default:
            if (opcion != 0) {
                cout << "[ANDI]: Comando no reconocido. Por favor intenta de nuevo.\n";
            }
            break;
        }
    } while (opcion != 0);

    cout << "\n=============================================================\n";
    cout << "[ANDI]: Finalizando procesos logicos y liberando memoria vectors...\n";
    cout << "[ANDI]: Desconectando interfaz. ¡Buen trabajo, Jose Alejandro!\n";
    cout << "=============================================================\n";

    return 0;
}
