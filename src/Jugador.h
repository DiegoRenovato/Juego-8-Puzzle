// Jugador.h
// Datos de un jugador en el reporte de puntuaciones.
#pragma once
#include <string>

/**
 * Clase Jugador
 * Guarda el alias, los puntos acumulados y la fecha de su ultima partida.
 */
class Jugador {
private:
    std::string alias;
    int puntos;
    std::string fecha;

public:
    Jugador(const std::string& alias, int puntos, const std::string& fecha);

    std::string obtenerAlias() const;
    int obtenerPuntos() const;
    std::string obtenerFecha() const;

    // Suma puntos y actualiza la fecha (acumulacion para el mismo alias).
    void sumarPuntos(int cantidad, const std::string& nuevaFecha);
};
