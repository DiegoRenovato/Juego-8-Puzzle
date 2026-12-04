// GestorPuntuaciones.cpp
#include "GestorPuntuaciones.h"
#include <algorithm>
#include <cctype>
#include <ctime>
#include <fstream>
#include <sstream>

GestorPuntuaciones::GestorPuntuaciones(const std::string& nombreArchivo)
    : nombreArchivo(nombreArchivo) {}

std::string GestorPuntuaciones::aMinusculas(const std::string& texto) {
    std::string resultado = texto;
    std::transform(resultado.begin(), resultado.end(), resultado.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return resultado;
}

// Cada linea tiene el formato alias|puntos|fecha. Las lineas dañadas se ignoran.
bool GestorPuntuaciones::cargar() {
    jugadores.clear();
    std::ifstream archivo(nombreArchivo);
    if (!archivo.is_open()) return false;

    std::string linea;
    while (std::getline(archivo, linea)) {
        std::stringstream flujo(linea);
        std::string alias, puntosTexto, fecha;
        if (!std::getline(flujo, alias, '|') || !std::getline(flujo, puntosTexto, '|') ||
            !std::getline(flujo, fecha, '|')) {
            continue;   // linea incompleta
        }
        try {
            jugadores.emplace_back(alias, std::stoi(puntosTexto), fecha);
        } catch (...) {
            continue;   // puntos no numericos
        }
    }
    return true;
}

// Sobrescribe el archivo con todos los jugadores en memoria.
bool GestorPuntuaciones::guardar() const {
    std::ofstream archivo(nombreArchivo, std::ios::trunc);
    if (!archivo.is_open()) return false;
    for (const Jugador& jugador : jugadores) {
        archivo << jugador.obtenerAlias() << '|' << jugador.obtenerPuntos() << '|'
                << jugador.obtenerFecha() << '\n';
    }
    return !archivo.fail();
}

// Si el alias ya existe se acumulan los puntos; si no, se agrega uno nuevo.
void GestorPuntuaciones::registrarPuntos(const std::string& alias, int puntos) {
    std::string fecha = obtenerFechaActual();
    for (Jugador& jugador : jugadores) {
        if (aMinusculas(jugador.obtenerAlias()) == aMinusculas(alias)) {
            jugador.sumarPuntos(puntos, fecha);
            return;
        }
    }
    jugadores.emplace_back(alias, puntos, fecha);
}

// Copia la lista y la ordena por puntos (descendente) y alias (empates).
std::vector<Jugador> GestorPuntuaciones::obtenerReporteOrdenado() const {
    std::vector<Jugador> copia = jugadores;
    std::sort(copia.begin(), copia.end(), [](const Jugador& a, const Jugador& b) {
        if (a.obtenerPuntos() != b.obtenerPuntos()) return a.obtenerPuntos() > b.obtenerPuntos();
        return a.obtenerAlias() < b.obtenerAlias();
    });
    return copia;
}

std::string GestorPuntuaciones::obtenerFechaActual() {
    std::time_t ahora = std::time(nullptr);
    char buffer[32];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M", std::localtime(&ahora));
    return std::string(buffer);
}
