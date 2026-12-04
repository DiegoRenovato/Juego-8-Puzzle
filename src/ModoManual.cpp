// ModoManual.cpp
#include "ModoManual.h"
#include <utility>

ModoManual::ModoManual(std::unique_ptr<Nivel> nivelElegido)
    : nivel(std::move(nivelElegido)), movimientos(0), sugerenciasUsadas(0),
      movimientosOptimos(0), posicionSugerida(-1), partidaGanada(false), partidaPerdida(false) {}

// Genera un tablero aleatorio que cumpla la dificultad minima del nivel.
void ModoManual::iniciar() {
    tableroMeta = Tablero();
    const int intentosMaximos = 50;
    int intentos = 0;
    do {
        tableroActual = Tablero();
        tableroActual.mezclarAleatorio(nivel->obtenerMovimientosMezcla());
        std::vector<Tablero> traza = buscador.resolver(tableroActual, tableroMeta);
        movimientosOptimos = traza.empty() ? 0 : static_cast<int>(traza.size()) - 1;
        ++intentos;
    } while (movimientosOptimos < nivel->obtenerDistanciaMinima() && intentos < intentosMaximos);

    movimientos = 0;
    sugerenciasUsadas = 0;
    posicionSugerida = -1;
    estadosVisitados.clear();
    estadosVisitados.insert(tableroActual.generarClave());
    partidaGanada = false;
    partidaPerdida = false;
}

// Intenta mover la pieza; revisa si se gano o si se rebaso el limite del nivel.
bool ModoManual::procesarClic(int posicion) {
    if (estaTerminado()) return false;
    if (!tableroActual.moverPieza(posicion)) return false;

    ++movimientos;
    posicionSugerida = -1;      // la sugerencia anterior ya no aplica
    estadosVisitados.insert(tableroActual.generarClave());

    if (tableroActual == tableroMeta) {
        partidaGanada = true;
    } else {
        int limite = nivel->obtenerLimiteMovimientos(movimientosOptimos);
        if (limite > 0 && movimientos >= limite) partidaPerdida = true;
    }
    return true;
}

bool ModoManual::estaTerminado() const { return partidaGanada || partidaPerdida; }

std::string ModoManual::obtenerEstado() const {
    if (partidaGanada) return "Ganaste";
    if (partidaPerdida) return "Perdiste";
    return "En juego";
}

// Usa A* con altura limitada. Una sugerencia ya mostrada no consume otra.
bool ModoManual::pedirSugerencia() {
    if (estaTerminado()) return false;
    if (posicionSugerida >= 0) return true;

    int restantes = obtenerSugerenciasRestantes();
    if (restantes == 0) return false;

    int posicion = buscador.sugerirMovimiento(tableroActual, tableroMeta,
                                              nivel->obtenerAlturaSugerencia(), estadosVisitados);
    if (posicion < 0) return false;

    posicionSugerida = posicion;
    ++sugerenciasUsadas;
    return true;
}

int ModoManual::obtenerPosicionSugerida() const { return posicionSugerida; }
int ModoManual::obtenerMovimientos() const { return movimientos; }
int ModoManual::obtenerSugerenciasUsadas() const { return sugerenciasUsadas; }

int ModoManual::obtenerSugerenciasRestantes() const {
    int limite = nivel->obtenerLimiteSugerencias();
    if (limite < 0) return -1;
    return limite - sugerenciasUsadas;
}

int ModoManual::obtenerLimiteMovimientos() const {
    return nivel->obtenerLimiteMovimientos(movimientosOptimos);
}

int ModoManual::obtenerMovimientosOptimos() const { return movimientosOptimos; }
bool ModoManual::haGanado() const { return partidaGanada; }
bool ModoManual::haPerdido() const { return partidaPerdida; }

int ModoManual::calcularPuntosObtenidos() const {
    if (!partidaGanada) return 0;
    return nivel->calcularPuntos(movimientos, movimientosOptimos, sugerenciasUsadas);
}

// Puntaje en vivo: lo que valdria la partida si se resolviera en este momento.
int ModoManual::calcularPuntosActuales() const {
    if (partidaPerdida) return 0;
    return nivel->calcularPuntos(movimientos, movimientosOptimos, sugerenciasUsadas);
}

const Nivel& ModoManual::obtenerNivel() const { return *nivel; }
