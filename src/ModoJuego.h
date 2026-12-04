// ModoJuego.h
// Clase base abstracta de los modos de juego (polimorfismo).
#pragma once
#include <string>
#include "Tablero.h"

/**
 * Clase abstracta ModoJuego
 * ModoManual y ModoInteligente heredan de ella y sobrescriben los metodos virtuales.
 * No depende de ninguna libreria grafica, asi que se puede probar sin ventana.
 */
class ModoJuego {
protected:
    Tablero tableroActual;      // estado que se muestra / se esta jugando
    Tablero tableroMeta;        // estado que se desea alcanzar

public:
    virtual ~ModoJuego() = default;

    virtual void iniciar() = 0;                         // prepara una partida nueva
    virtual bool procesarClic(int posicion) = 0;        // reacciona a un clic; true si hubo cambio
    virtual bool estaTerminado() const = 0;             // indica si el modo ya concluyo
    virtual std::string obtenerEstado() const = 0;      // texto de estado para la interfaz

    const Tablero& obtenerTablero() const { return tableroActual; }
    const Tablero& obtenerMeta() const { return tableroMeta; }
};
