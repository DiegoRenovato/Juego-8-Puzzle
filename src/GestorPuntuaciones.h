// GestorPuntuaciones.h
// Manejo del archivo de texto con las puntuaciones (alias|puntos|fecha).
#pragma once
#include <string>
#include <vector>
#include "Jugador.h"

/**
 * Clase GestorPuntuaciones
 * Lee y escribe el archivo de puntuaciones. Estructura de datos: vector de Jugador.
 */
class GestorPuntuaciones {
private:
    std::string nombreArchivo;
    std::vector<Jugador> jugadores;

    // Convierte un texto a minusculas (para comparar alias sin distinguir mayusculas).
    static std::string aMinusculas(const std::string& texto);

public:
    explicit GestorPuntuaciones(const std::string& nombreArchivo);

    // Lee el archivo. Devuelve false si no se pudo abrir (p. ej. aun no existe).
    bool cargar();

    // Escribe el archivo. Devuelve false si hubo error de escritura.
    bool guardar() const;

    // Suma puntos al jugador (lo crea si no existe).
    void registrarPuntos(const std::string& alias, int puntos);

    // Lista de jugadores ordenada de mayor a menor puntuacion.
    std::vector<Jugador> obtenerReporteOrdenado() const;

    // Fecha y hora actuales como texto "AAAA-MM-DD HH:MM".
    static std::string obtenerFechaActual();
};
