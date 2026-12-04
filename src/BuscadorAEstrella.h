// BuscadorAEstrella.h
// Algoritmo A* con heuristica de distancia Manhattan para el 8-puzzle.
#pragma once
#include <memory>
#include <string>
#include <unordered_set>
#include <vector>
#include "Tablero.h"

/**
 * Nodo del arbol de busqueda.
 * Guarda el estado, el costo real g(n), la heuristica h(n) y un puntero
 * al nodo padre para poder reconstruir el camino al final.
 */
struct Nodo {
    Tablero estado;
    int costoReal;                      // g(n): movimientos desde el inicio
    int heuristica;                     // h(n): distancia Manhattan a la meta
    std::shared_ptr<Nodo> padre;        // nodo desde el que se genero

    int costoTotal() const { return costoReal + heuristica; }   // f(n) = g(n) + h(n)
};

/**
 * Clase BuscadorAEstrella
 * Usa una cola de prioridad (lista abierta) y una tabla hash (estados vistos).
 */
class BuscadorAEstrella {
private:
    typedef std::shared_ptr<Nodo> NodoPtr;

    // Explora el arbol de estados. Si alturaMaxima < 0 busca la solucion completa;
    // si no, limita la profundidad y regresa la hoja de menor f(n) (la mas prometedora).
    // estadosProhibidos: claves de estados que no se deben volver a visitar.
    NodoPtr explorar(const Tablero& inicio, const Tablero& meta, int alturaMaxima,
                     const std::unordered_set<std::string>& estadosProhibidos) const;

    // Sube por los padres del nodo final y devuelve la lista inicio -> meta.
    std::vector<Tablero> reconstruirTraza(NodoPtr nodoFinal) const;

public:
    // h(n): suma de |dfila| + |dcolumna| de cada ficha (sin contar el hueco).
    static int calcularManhattan(const Tablero& actual, const Tablero& meta);

    // Solucion optima completa. Devuelve la traza de estados (vacia si no hay).
    std::vector<Tablero> resolver(const Tablero& inicio, const Tablero& meta) const;

    // Sugerencia de jugada: devuelve la POSICION de la pieza que conviene mover
    // (o -1 si no hay sugerencia). El arbol se limita a alturaMaxima niveles.
    // estadosVisitados: claves de estados ya recorridos en la partida; se evitan
    // para que la sugerencia no entre en ciclos.
    int sugerirMovimiento(const Tablero& actual, const Tablero& meta, int alturaMaxima,
                          const std::unordered_set<std::string>& estadosVisitados =
                              std::unordered_set<std::string>()) const;
};
