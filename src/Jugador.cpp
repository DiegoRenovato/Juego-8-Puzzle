// Jugador.cpp
#include "Jugador.h"

Jugador::Jugador(const std::string& alias, int puntos, const std::string& fecha)
    : alias(alias), puntos(puntos), fecha(fecha) {}

std::string Jugador::obtenerAlias() const { return alias; }
int Jugador::obtenerPuntos() const { return puntos; }
std::string Jugador::obtenerFecha() const { return fecha; }

// Acumula los puntos nuevos y guarda la fecha de la partida mas reciente.
void Jugador::sumarPuntos(int cantidad, const std::string& nuevaFecha) {
    puntos += cantidad;
    fecha = nuevaFecha;
}
