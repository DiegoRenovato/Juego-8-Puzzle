// main.cpp
// Punto de entrada del programa.
#ifdef _WIN32
#include <windows.h>
#endif
#include "Consola.h"

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);    // para ver acentos en la consola de Windows
#endif
    Consola consola;
    consola.ejecutar();
    return 0;
}
