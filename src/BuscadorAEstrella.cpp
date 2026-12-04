// BuscadorAEstrella.cpp
#include "BuscadorAEstrella.h"
#include <algorithm>
#include <cstdlib>
#include <queue>
#include <string>
#include <unordered_map>

namespace {
    // Comparador de la cola de prioridad: saca primero el nodo con menor f(n);
    // en empate, el que tenga menor h(n) (mas cerca de la meta).
    struct ComparadorNodos {
        bool operator()(const std::shared_ptr<Nodo>& a, const std::shared_ptr<Nodo>& b) const {
            if (a->costoTotal() != b->costoTotal()) return a->costoTotal() > b->costoTotal();
            return a->heuristica > b->heuristica;
        }
    };
}

// Para cada ficha 1..8 suma la distancia vertical + horizontal a su lugar meta.
int BuscadorAEstrella::calcularManhattan(const Tablero& actual, const Tablero& meta) {
    int distanciaTotal = 0;
    for (int ficha = 1; ficha < Tablero::TOTAL; ++ficha) {
        int posActual = actual.obtenerPosicionDeValor(ficha);
        int posMeta = meta.obtenerPosicionDeValor(ficha);
        distanciaTotal += std::abs(posActual / Tablero::LADO - posMeta / Tablero::LADO)
                        + std::abs(posActual % Tablero::LADO - posMeta % Tablero::LADO);
    }
    return distanciaTotal;
}

// Ciclo de A*: seleccion del menor f(n), expansion y generacion de sucesores.
BuscadorAEstrella::NodoPtr BuscadorAEstrella::explorar(
        const Tablero& inicio, const Tablero& meta, int alturaMaxima,
        const std::unordered_set<std::string>& estadosProhibidos) const {
    std::priority_queue<NodoPtr, std::vector<NodoPtr>, ComparadorNodos> abiertos;
    std::unordered_map<std::string, int> mejorCosto;     // menor g conocido por estado

    NodoPtr raiz = std::make_shared<Nodo>(Nodo{inicio, 0, calcularManhattan(inicio, meta), nullptr});
    abiertos.push(raiz);
    mejorCosto[inicio.generarClave()] = 0;

    NodoPtr mejorParcial = nullptr;   // nodo mas cercano a la meta (modo con altura limitada)

    while (!abiertos.empty()) {
        // 1. Seleccion: nodo con menor f(n)
        NodoPtr actual = abiertos.top();
        abiertos.pop();

        // Descarta entradas viejas (ya se encontro un camino mas corto a ese estado)
        if (actual->costoReal > mejorCosto[actual->estado.generarClave()]) continue;

        // Si es la meta, A* garantiza que el camino es optimo
        if (actual->estado == meta) return actual;

        // Guarda el nodo alcanzable mas cercano a la solucion
        if (actual != raiz) {
            if (!mejorParcial || actual->heuristica < mejorParcial->heuristica ||
                (actual->heuristica == mejorParcial->heuristica &&
                 actual->costoReal < mejorParcial->costoReal)) {
                mejorParcial = actual;
            }
        }

        // Controla la altura del arbol: al llegar al nivel limite no se expande mas.
        // Como los nodos salen por menor f(n), el primero que llega al limite es
        // la hoja mas prometedora (evita que la sugerencia oscile entre estados).
        if (alturaMaxima >= 0 && actual->costoReal >= alturaMaxima) return actual;

        // 2-4. Expansion: un sucesor por cada movimiento legal
        for (const Tablero& vecino : actual->estado.obtenerVecinos()) {
            int nuevoCosto = actual->costoReal + 1;
            std::string clave = vecino.generarClave();
            if (estadosProhibidos.count(clave) > 0 && vecino != meta) continue;   // evita ciclos
            auto encontrado = mejorCosto.find(clave);
            if (encontrado == mejorCosto.end() || nuevoCosto < encontrado->second) {
                mejorCosto[clave] = nuevoCosto;
                abiertos.push(std::make_shared<Nodo>(
                    Nodo{vecino, nuevoCosto, calcularManhattan(vecino, meta), actual}));
            }
        }
    }
    return (alturaMaxima >= 0) ? mejorParcial : nullptr;
}

// Recorre los padres desde la meta hasta la raiz y voltea la lista.
std::vector<Tablero> BuscadorAEstrella::reconstruirTraza(NodoPtr nodoFinal) const {
    std::vector<Tablero> traza;
    for (NodoPtr nodo = nodoFinal; nodo != nullptr; nodo = nodo->padre) {
        traza.push_back(nodo->estado);
    }
    std::reverse(traza.begin(), traza.end());
    return traza;
}

// Solucion completa (sin limite de altura).
std::vector<Tablero> BuscadorAEstrella::resolver(const Tablero& inicio, const Tablero& meta) const {
    if (!inicio.esResolubleHacia(meta)) return std::vector<Tablero>();
    NodoPtr nodoFinal = explorar(inicio, meta, -1, std::unordered_set<std::string>());
    if (!nodoFinal) return std::vector<Tablero>();
    return reconstruirTraza(nodoFinal);
}

// Genera el arbol limitado y devuelve la pieza (posicion) del primer movimiento
// del camino que lleva al nodo mas cercano a la solucion.
int BuscadorAEstrella::sugerirMovimiento(const Tablero& actual, const Tablero& meta,
                                         int alturaMaxima,
                                         const std::unordered_set<std::string>& estadosVisitados) const {
    if (actual == meta || !actual.esResolubleHacia(meta)) return -1;
    NodoPtr destino = explorar(actual, meta, alturaMaxima, estadosVisitados);
    if (!destino || !destino->padre) {
        // Si todo estaba bloqueado por el historial, se intenta sin restricciones
        destino = explorar(actual, meta, alturaMaxima, std::unordered_set<std::string>());
    }
    if (!destino || !destino->padre) return -1;
    // Sube hasta el hijo directo de la raiz (la jugada que se sugiere)
    while (destino->padre->padre) {
        destino = destino->padre;
    }
    // La pieza que se movio ahora ocupa el lugar del hueco anterior,
    // y el nuevo hueco esta donde estaba esa pieza.
    return destino->estado.buscarHueco();
}
