// main.cpp
// Punto de entrada del programa.
#include <iostream>
#include "Aplicacion.h"

int main() {
    Aplicacion aplicacion;
    if (!aplicacion.inicializar()) {
        std::cerr << "No se pudo cargar ninguna fuente. Copia un archivo .ttf como "
                     "assets/fuente.ttf junto al ejecutable.\n";
        return 1;
    }
    aplicacion.ejecutar();
    return 0;
}
