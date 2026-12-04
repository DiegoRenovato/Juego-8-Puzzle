// ModoManual.cpp
#include "ModoManual.h"

ModoManual::ModoManual() : movimientos(0), partidaGanada(false) {}

// Mezcla el tablero con movimientos legales y reinicia los contadores.
void ModoManual::iniciar() {
    tableroMeta = Tablero();
    do {
        tableroActual = Tablero();
        tableroActual.mezclarAleatorio(30);
    } while (tableroActual == tableroMeta);

    movimientos = 0;
    partidaGanada = false;
}

// Intenta mover la pieza y revisa si se llego a la meta.
bool ModoManual::procesarClic(int posicion) {
    if (estaTerminado()) return false;
    if (!tableroActual.moverPieza(posicion)) return false;

    ++movimientos;

    if (tableroActual == tableroMeta) partidaGanada = true;
    return true;
}

bool ModoManual::estaTerminado() const { return partidaGanada; }

std::string ModoManual::obtenerEstado() const {
    return partidaGanada ? "Ganaste" : "En juego";
}

int ModoManual::obtenerMovimientos() const { return movimientos; }

bool ModoManual::haGanado() const { return partidaGanada; }

