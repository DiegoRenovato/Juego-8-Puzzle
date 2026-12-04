// main.cpp
// Punto de entrada del programa.
#include <iostream>
#include "Aplicacion.h"

int main() {
    Aplicacion aplicacion;
    if (!aplicacion.inicializar()) {
        std::cerr << "No se pudo cargar ninguna fuente. Copia Sora-Regular.ttf y Sora-Bold.ttf "
                     "en la carpeta assets/ (ver assets/LEEME.txt).\n";
        return 1;
    }
    aplicacion.ejecutar();
    return 0;
}
