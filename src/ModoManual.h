// ModoManual.h
#pragma once
#include <memory>
#include <string>
#include <unordered_set>
#include "BuscadorAEstrella.h"
#include "ModoJuego.h"
#include "Nivel.h"

/**
 * Clase ModoManual (hereda de ModoJuego)
 * El jugador mueve las piezas, puede iniciar otro juego aleatorio y pedir
 * sugerencias calculadas con A*. Las reglas dependen del Nivel recibido.
 */
class ModoManual : public ModoJuego {
private:
    std::unique_ptr<Nivel> nivel;       // reglas del nivel (polimorfismo)
    BuscadorAEstrella buscador;         // calcula optimos y sugerencias
    int movimientos;                    // movimientos realizados
    int sugerenciasUsadas;              // sugerencias consumidas
    int movimientosOptimos;             // minimo posible desde el estado inicial
    int posicionSugerida;               // pieza resaltada (-1 = ninguna)
    std::unordered_set<std::string> estadosVisitados;   // historial para que A* no cicle
    bool partidaGanada;
    bool partidaPerdida;

public:
    explicit ModoManual(std::unique_ptr<Nivel> nivelElegido);

    void iniciar() override;                    // nuevo juego aleatorio
    bool procesarClic(int posicion) override;   // mover pieza
    bool estaTerminado() const override;
    std::string obtenerEstado() const override;

    bool pedirSugerencia();                     // calcula la jugada sugerida con A*
    int obtenerPosicionSugerida() const;
    int obtenerMovimientos() const;
    int obtenerSugerenciasUsadas() const;
    int obtenerSugerenciasRestantes() const;    // -1 si son ilimitadas
    int obtenerLimiteMovimientos() const;       // 0 si no hay limite
    int obtenerMovimientosOptimos() const;
    bool haGanado() const;
    bool haPerdido() const;
    int calcularPuntosObtenidos() const;        // puntos si ganó, 0 en otro caso
    int calcularPuntosActuales() const;         // puntos que se obtendrían si se ganara ahora
    const Nivel& obtenerNivel() const;
};
