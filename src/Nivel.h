// Nivel.h
// Jerarquia de niveles (herencia + polimorfismo): cada nivel define sus reglas.
#pragma once
#include <algorithm>
#include <string>
#include <vector>

/**
 * Clase abstracta Nivel
 * Define las reglas que cambian entre nivel 1 y nivel 2.
 */
class Nivel {
public:
    virtual ~Nivel() = default;

    virtual std::string obtenerNombre() const = 0;
    virtual std::vector<std::string> obtenerReglas() const = 0;      // texto para el menu
    virtual int obtenerMovimientosMezcla() const = 0;                // movimientos para mezclar
    virtual int obtenerDistanciaMinima() const = 0;                  // optimo minimo del tablero generado
    virtual int obtenerLimiteSugerencias() const = 0;                // -1 = ilimitadas
    virtual int obtenerLimiteMovimientos(int movimientosOptimos) const = 0;   // 0 = sin limite
    virtual int obtenerAlturaSugerencia() const = 0;                 // altura del arbol de A* al sugerir
    virtual int calcularPuntos(int movimientos, int movimientosOptimos,
                               int sugerenciasUsadas) const = 0;     // puntos al ganar
};

/** Nivel 1: relajado, sugerencias ilimitadas y sin limite de movimientos. */
class NivelUno : public Nivel {
public:
    std::string obtenerNombre() const override { return "Nivel 1 - Principiante"; }

    std::vector<std::string> obtenerReglas() const override {
        return {
            "Tablero mezclado con al menos 6 movimientos de distancia.",
            "Sugerencias ilimitadas (cada una resta 2 puntos).",
            "Sin límite de movimientos.",
            "Puntos base: 100. Cada movimiento extra sobre el mínimo resta 3.",
            "Puntaje mínimo al ganar: 10."
        };
    }

    int obtenerMovimientosMezcla() const override { return 30; }
    int obtenerDistanciaMinima() const override { return 6; }
    int obtenerLimiteSugerencias() const override { return -1; }
    int obtenerLimiteMovimientos(int) const override { return 0; }
    int obtenerAlturaSugerencia() const override { return 12; }

    int calcularPuntos(int movimientos, int movimientosOptimos, int sugerenciasUsadas) const override {
        int extras = std::max(0, movimientos - movimientosOptimos);
        return std::max(10, 100 - 3 * extras - 2 * sugerenciasUsadas);
    }
};

/** Nivel 2: dificil, pocas sugerencias y limite de movimientos. */
class NivelDos : public Nivel {
public:
    std::string obtenerNombre() const override { return "Nivel 2 - Experto"; }

    std::vector<std::string> obtenerReglas() const override {
        return {
            "Tablero mezclado con al menos 16 movimientos de distancia.",
            "Solo 3 sugerencias (cada una resta 25 puntos).",
            "Límite de movimientos: 3 veces el mínimo + 10. Si se rebasa, pierdes.",
            "Puntos base: 300. Cada movimiento extra sobre el mínimo resta 5.",
            "Puntaje mínimo al ganar: 30."
        };
    }

    int obtenerMovimientosMezcla() const override { return 80; }
    int obtenerDistanciaMinima() const override { return 16; }
    int obtenerLimiteSugerencias() const override { return 3; }
    int obtenerLimiteMovimientos(int movimientosOptimos) const override { return movimientosOptimos * 3 + 10; }
    int obtenerAlturaSugerencia() const override { return 8; }

    int calcularPuntos(int movimientos, int movimientosOptimos, int sugerenciasUsadas) const override {
        int extras = std::max(0, movimientos - movimientosOptimos);
        return std::max(30, 300 - 5 * extras - 25 * sugerenciasUsadas);
    }
};
