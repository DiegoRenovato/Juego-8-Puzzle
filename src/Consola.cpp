// Consola.cpp
#include "Consola.h"
#include <cctype>
#include <iomanip>
#include <iostream>
#include <vector>

namespace {
    // Se lanza cuando se cierra la entrada estandar (fin de archivo).
    struct FinDeEntrada {};

    // Convierte un texto completo en entero; false si tiene otros caracteres.
    bool convertirEntero(const std::string& texto, int& valor) {
        try {
            std::size_t usados = 0;
            valor = std::stoi(texto, &usados);
            return usados == texto.size();
        } catch (...) {
            return false;
        }
    }

    std::string aMinusculas(std::string texto) {
        for (char& c : texto) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        return texto;
    }
}

Consola::Consola()
{}

std::string Consola::leerLinea(const std::string& mensaje) {
    std::cout << mensaje << std::flush;
    std::string linea;
    if (!std::getline(std::cin, linea)) throw FinDeEntrada();
    std::size_t inicio = linea.find_first_not_of(" \t\r");
    if (inicio == std::string::npos) return "";
    std::size_t fin = linea.find_last_not_of(" \t\r");
    return linea.substr(inicio, fin - inicio + 1);
}

int Consola::leerEntero(const std::string& mensaje, int minimo, int maximo) {
    while (true) {
        int valor = 0;
        if (convertirEntero(leerLinea(mensaje), valor) && valor >= minimo && valor <= maximo) return valor;
        std::cout << "Entrada no válida. Escribe un número entre " << minimo << " y " << maximo << ".\n";
    }
}

void Consola::dibujarTablero(const Tablero& tablero) {
    const std::string separador = "+---+---+---+\n";
    for (int fila = 0; fila < Tablero::LADO; ++fila) {
        std::cout << separador;
        for (int columna = 0; columna < Tablero::LADO; ++columna) {
            int valor = tablero.obtenerValor(fila * Tablero::LADO + columna);
            std::cout << "| " << (valor == 0 ? std::string(" ") : std::to_string(valor)) << " ";
        }
        std::cout << "|\n";
    }
    std::cout << separador;
}

// Partida manual: el jugador escribe el numero de la ficha que quiere mover.
void Consola::jugarManual() {
    ModoManual modo;
    modo.iniciar();

    while (true) {
        std::cout << "\n";
        dibujarTablero(modo.obtenerTablero());
        std::cout << "Movimientos: " << modo.obtenerMovimientos();
        std::cout << "   Sugerencias usadas: " << modo.obtenerSugerenciasUsadas();
        std::cout << "\n";

        std::string opciones;
        if (modo.estaTerminado()) {
            opciones = "n = nuevo juego, m = menú: ";
        } else {
            opciones = "Ficha a mover (1-8)";
            opciones += ", s = sugerir";
            opciones += ", n = nuevo juego, m = menú: ";
        }
        std::string comando = aMinusculas(leerLinea(opciones));

        if (comando == "m") {
            return;
        } else if (comando == "n") {
            modo.iniciar();
        } else if (comando == "s") {
            if (modo.pedirSugerencia()) {
                int ficha = modo.obtenerTablero().obtenerValor(modo.obtenerPosicionSugerida());
                std::cout << "Pista: desliza el " << ficha << " hacia el espacio libre.\n";
            } else {
                std::cout << "No hay sugerencias disponibles.\n";
            }
        } else {
            int ficha = 0;
            if (modo.estaTerminado()) {
                std::cout << "La partida ya terminó.\n";
            } else if (!convertirEntero(comando, ficha) || ficha < 1 || ficha > 8) {
                std::cout << "Opción no válida.\n";
            } else if (!modo.procesarClic(modo.obtenerTablero().obtenerPosicionDeValor(ficha))) {
                std::cout << "Esa ficha no está junto al espacio libre.\n";
            } else if (modo.haGanado()) {
                std::cout << "\n";
                dibujarTablero(modo.obtenerTablero());
                std::cout << "¡Ganaste en " << modo.obtenerMovimientos() << " movimientos!\n";
            }
        }
    }
}

void Consola::ejecutar() {
    const int opcionMaxima = 1;
    try {
        while (true) {
            std::cout << "\n=== 8-PUZZLE ===\n1. Modo manual\n";
            std::cout << "0. Salir\n";
            int opcion = leerEntero("Opción: ", 0, opcionMaxima);

            if (opcion == 0) return;
            if (opcion == 1) jugarManual();
        }
    } catch (const FinDeEntrada&) {
        std::cout << "\n";
    }
}
