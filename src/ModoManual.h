// ModoManual.h
#pragma once
#include <string>
#include <unordered_set>
#include "BuscadorAEstrella.h"
#include "ModoJuego.h"

/**
 * Clase ModoManual (hereda de ModoJuego)
 * El jugador mueve las piezas, puede iniciar otro juego aleatorio y pedir
 * sugerencias calculadas con A*.
 */
class ModoManual : public ModoJuego {
private:
    BuscadorAEstrella buscador;         // calcula optimos y sugerencias
    int movimientos;                    // movimientos realizados
    int sugerenciasUsadas;              // sugerencias consumidas
    int movimientosOptimos;             // minimo posible desde el estado inicial
    int posicionSugerida;               // pieza resaltada (-1 = ninguna)
    std::unordered_set<std::string> estadosVisitados;   // historial para que A* no cicle
    bool partidaGanada;

public:
    ModoManual();

    void iniciar() override;                    // nuevo juego aleatorio
    bool procesarClic(int posicion) override;   // mover pieza
    bool estaTerminado() const override;
    std::string obtenerEstado() const override;

    bool pedirSugerencia();                     // calcula la jugada sugerida con A*
    int obtenerPosicionSugerida() const;
    int obtenerMovimientos() const;
    int obtenerSugerenciasUsadas() const;
    int obtenerMovimientosOptimos() const;
    bool haGanado() const;
    int calcularPuntosObtenidos() const;        // puntos si ganó, 0 en otro caso
};
