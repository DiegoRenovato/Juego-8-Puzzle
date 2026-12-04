// ModoManual.h
#pragma once
#include <string>
#include "ModoJuego.h"

/**
 * Clase ModoManual (hereda de ModoJuego)
 * El jugador mueve las piezas y puede iniciar otro juego aleatorio.
 */
class ModoManual : public ModoJuego {
private:
    int movimientos;                    // movimientos realizados
    bool partidaGanada;

public:
    ModoManual();

    void iniciar() override;                    // nuevo juego aleatorio
    bool procesarClic(int posicion) override;   // mover pieza
    bool estaTerminado() const override;
    std::string obtenerEstado() const override;

    int obtenerMovimientos() const;
    bool haGanado() const;
};
