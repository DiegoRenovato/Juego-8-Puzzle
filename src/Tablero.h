// Tablero.h
// Representa un estado del 8-puzzle (cuadricula de 3x3).
#pragma once
#include <array>
#include <string>
#include <vector>

/**
 * Clase Tablero
 * Guarda las 9 casillas del juego. El valor 0 representa el espacio libre.
 * Las posiciones se numeran por filas: 0 1 2 / 3 4 5 / 6 7 8.
 * Encapsula todas las reglas de movimiento y de validacion de un estado.
 */
class Tablero {
public:
    static constexpr int LADO = 3;              // piezas por lado
    static constexpr int TOTAL = LADO * LADO;   // casillas totales

private:
    std::array<int, TOTAL> casillas;            // contenido de cada posicion

public:
    // Crea el tablero en el estado meta clasico: 1 2 3 / 4 5 6 / 7 8 _
    Tablero();

    // Crea un tablero a partir de 9 valores (no valida; usar esValido()).
    explicit Tablero(const std::array<int, TOTAL>& valores);

    // Devuelve la ficha de una posicion (-1 si la posicion no existe).
    int obtenerValor(int posicion) const;

    // Devuelve la posicion donde esta una ficha (-1 si no se encuentra).
    int obtenerPosicionDeValor(int valor) const;

    // Devuelve la posicion del espacio libre.
    int buscarHueco() const;

    // Intercambia el contenido de dos casillas (se usa al editar inicio/meta).
    void intercambiarCasillas(int posicionA, int posicionB);

    // Indica si dos posiciones son vecinas (arriba, abajo, izquierda o derecha).
    static bool sonAdyacentes(int posicionA, int posicionB);

    // Indica si la pieza de esa posicion esta junto al espacio libre.
    bool puedeMoverse(int posicionPieza) const;

    // Mueve la pieza al espacio libre si es legal. Devuelve true si se movio.
    bool moverPieza(int posicionPieza);

    // Genera todos los estados alcanzables con un movimiento (maximo 4).
    std::vector<Tablero> obtenerVecinos() const;

    // Verifica que contenga las fichas 0..8 exactamente una vez.
    bool esValido() const;

    // Cuenta las inversiones (pares de fichas fuera de orden, sin el hueco).
    int contarInversiones() const;

    // Indica si este estado puede transformarse en la meta (paridad de inversiones).
    bool esResolubleHacia(const Tablero& meta) const;

    // Mezcla con movimientos legales (el resultado siempre es resoluble).
    void mezclarAleatorio(int cantidadMovimientos);

    // Texto unico que identifica el estado (para tablas de estados visitados).
    std::string generarClave() const;

    bool operator==(const Tablero& otro) const;
    bool operator!=(const Tablero& otro) const;
};
