// ModoManual.cpp
#include "ModoManual.h"
#include <algorithm>

ModoManual::ModoManual()
    : movimientos(0), sugerenciasUsadas(0), movimientosOptimos(0), posicionSugerida(-1),
      partidaGanada(false) {}

// Mezcla el tablero con movimientos legales y reinicia los contadores.
void ModoManual::iniciar() {
    tableroMeta = Tablero();
    do {
        tableroActual = Tablero();
        tableroActual.mezclarAleatorio(30);
    } while (tableroActual == tableroMeta);
    std::vector<Tablero> traza = buscador.resolver(tableroActual, tableroMeta);
    movimientosOptimos = traza.empty() ? 0 : static_cast<int>(traza.size()) - 1;

    movimientos = 0;
    sugerenciasUsadas = 0;
    posicionSugerida = -1;
    estadosVisitados.clear();
    estadosVisitados.insert(tableroActual.generarClave());
    partidaGanada = false;
}

// Intenta mover la pieza y revisa si se llego a la meta.
bool ModoManual::procesarClic(int posicion) {
    if (estaTerminado()) return false;
    if (!tableroActual.moverPieza(posicion)) return false;

    ++movimientos;
    posicionSugerida = -1;      // la sugerencia anterior ya no aplica
    estadosVisitados.insert(tableroActual.generarClave());

    if (tableroActual == tableroMeta) partidaGanada = true;
    return true;
}

bool ModoManual::estaTerminado() const { return partidaGanada; }

std::string ModoManual::obtenerEstado() const {
    return partidaGanada ? "Ganaste" : "En juego";
}

// Usa A* con altura limitada. Una sugerencia ya mostrada no consume otra.
bool ModoManual::pedirSugerencia() {
    if (estaTerminado()) return false;
    if (posicionSugerida >= 0) return true;

    const int altura = 12;
    int posicion = buscador.sugerirMovimiento(tableroActual, tableroMeta, altura, estadosVisitados);
    if (posicion < 0) return false;

    posicionSugerida = posicion;
    ++sugerenciasUsadas;
    return true;
}

int ModoManual::obtenerPosicionSugerida() const { return posicionSugerida; }
int ModoManual::obtenerMovimientos() const { return movimientos; }
int ModoManual::obtenerSugerenciasUsadas() const { return sugerenciasUsadas; }

int ModoManual::obtenerMovimientosOptimos() const { return movimientosOptimos; }
bool ModoManual::haGanado() const { return partidaGanada; }

// Puntos: 100 base, -3 por cada movimiento extra sobre el minimo y -2 por sugerencia.
int ModoManual::calcularPuntosObtenidos() const {
    if (!partidaGanada) return 0;
    int extras = std::max(0, movimientos - movimientosOptimos);
    return std::max(10, 100 - 3 * extras - 2 * sugerenciasUsadas);
}
