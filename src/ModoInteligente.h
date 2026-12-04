// ModoInteligente.h
#pragma once
#include <vector>
#include "BuscadorAEstrella.h"
#include "ModoJuego.h"

/**
 * Clase ModoInteligente (hereda de ModoJuego)
 * El jugador elige el punto de inicio y la meta; A* calcula la solucion y se
 * muestra paso a paso. La traza se guarda en un vector de tableros.
 */
class ModoInteligente : public ModoJuego {
private:
    BuscadorAEstrella buscador;
    std::vector<Tablero> traza;         // estados desde el inicio hasta la meta
    size_t pasoActual;                  // indice del paso mostrado
    bool solucionCalculada;
    std::string motivoError;            // por que no se pudo resolver

    void invalidarSolucion();           // borra la traza al cambiar inicio o meta

public:
    ModoInteligente();

    void iniciar() override;                    // inicio aleatorio y meta clasica
    bool procesarClic(int posicion) override;   // avanza un paso de la solucion
    bool estaTerminado() const override;
    std::string obtenerEstado() const override;

    void generarInicioAleatorio();                              // inicio aleatorio resoluble hacia la meta actual
    void restablecerMetaClasica();                              // meta 1 2 3 / 4 5 6 / 7 8 _
    void intercambiarCasillasInicio(int posicionA, int posicionB);
    void intercambiarCasillasMeta(int posicionA, int posicionB);

    bool calcularSolucion();                    // valida y ejecuta A*; false si no se puede
    bool avanzarPaso();
    bool retrocederPaso();

    const Tablero& obtenerInicio() const;
    const Tablero& obtenerTableroDelPaso() const;
    int obtenerPosicionPiezaMovida() const;     // pieza que se movio en el paso actual (-1 si ninguna)
    size_t obtenerPasoActual() const;
    size_t obtenerTotalPasos() const;           // movimientos de la solucion
    bool haySolucion() const;
    const std::string& obtenerMotivoError() const;
};
