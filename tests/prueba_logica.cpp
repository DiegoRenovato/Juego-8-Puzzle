// prueba_logica.cpp
// Pruebas de la logica del juego (sin SFML). Se compila con el objetivo "prueba_logica".
#include <cstdio>
#include <iostream>
#include <memory>
#include "../src/BuscadorAEstrella.h"
#include "../src/GestorPuntuaciones.h"
#include "../src/ModoInteligente.h"
#include "../src/ModoManual.h"

static int fallos = 0;

// Imprime OK / FALLO segun la condicion.
static void verificar(bool condicion, const std::string& descripcion) {
    std::cout << (condicion ? "[OK]    " : "[FALLO] ") << descripcion << "\n";
    if (!condicion) ++fallos;
}

int main() {
    // Ejemplo del PDF: h(n) = 4 para 1 3 6 / 4 2 5 / 7 8 _
    Tablero ejemplo(std::array<int, 9>{1, 3, 6, 4, 2, 5, 7, 8, 0});
    Tablero meta;
    verificar(BuscadorAEstrella::calcularManhattan(ejemplo, meta) == 4, "Manhattan del ejemplo del PDF = 4");

    // Movimientos legales
    Tablero t;
    verificar(!t.moverPieza(0), "No se puede mover una pieza lejana al hueco");
    verificar(t.moverPieza(5) && t.buscarHueco() == 5, "Se mueve una pieza adyacente");
    verificar(t.obtenerVecinos().size() >= 2 && t.obtenerVecinos().size() <= 4, "Vecinos entre 2 y 4");

    // Validacion y resolubilidad
    Tablero repetido(std::array<int, 9>{1, 1, 3, 4, 5, 6, 7, 8, 0});
    verificar(!repetido.esValido(), "Detecta fichas repetidas");
    Tablero imposible(std::array<int, 9>{2, 1, 3, 4, 5, 6, 7, 8, 0});
    verificar(!imposible.esResolubleHacia(meta), "Detecta estado irresoluble");

    // El estado de ejemplo del PDF solo sirve para calcular h(n): NO es resoluble.
    BuscadorAEstrella buscador;
    verificar(!ejemplo.esResolubleHacia(meta) && buscador.resolver(ejemplo, meta).empty(),
              "El estado del PDF es irresoluble y el programa lo detecta");

    // A* completo con un estado resoluble
    ejemplo = Tablero(std::array<int, 9>{1, 2, 3, 4, 0, 6, 7, 5, 8});
    std::vector<Tablero> traza = buscador.resolver(ejemplo, meta);
    verificar(!traza.empty() && traza.front() == ejemplo && traza.back() == meta, "A* encuentra traza inicio->meta");
    std::cout << "        pasos de la solucion: " << traza.size() - 1 << "\n";
    bool trazaLegal = true;
    for (size_t i = 1; i < traza.size(); ++i) {
        bool vecino = false;
        for (const Tablero& v : traza[i - 1].obtenerVecinos()) vecino = vecino || (v == traza[i]);
        trazaLegal = trazaLegal && vecino;
    }
    verificar(trazaLegal, "Cada paso de la traza es un movimiento legal");
    verificar(buscador.resolver(imposible, meta).empty(), "A* no cicla con estado irresoluble");

    // Peor caso conocido (31 movimientos): 8 6 7 / 2 5 4 / 3 _ 1
    Tablero peor(std::array<int, 9>{8, 6, 7, 2, 5, 4, 3, 0, 1});
    std::vector<Tablero> trazaPeor = buscador.resolver(peor, meta);
    verificar(trazaPeor.size() == 32, "Peor caso 8-puzzle resuelto en 31 movimientos (optimo)");

    // Sugerencias: seguirlas siempre debe llevar a la meta (300 tableros al azar, alturas 8 y 12)
    int noResueltos = 0;
    for (int altura : {8, 12}) {
        for (int i = 0; i < 150; ++i) {
            Tablero actual;
            actual.mezclarAleatorio(80);
            int guardia = 0;
            std::unordered_set<std::string> visitados{actual.generarClave()};
            while (actual != meta && guardia < 300) {
                int pos = buscador.sugerirMovimiento(actual, meta, altura, visitados);
                if (pos < 0 || !actual.moverPieza(pos)) break;
                visitados.insert(actual.generarClave());
                ++guardia;
            }
            if (actual != meta) ++noResueltos;
        }
    }
    verificar(noResueltos == 0, "Seguir las sugerencias resuelve 300/300 tableros (fallidos: " +
              std::to_string(noResueltos) + ")");

    // Modo manual nivel 1 y 2
    for (int n = 1; n <= 2; ++n) {
        std::unique_ptr<Nivel> nivel;
        if (n == 1) nivel = std::make_unique<NivelUno>(); else nivel = std::make_unique<NivelDos>();
        ModoManual manual(std::move(nivel));
        manual.iniciar();
        verificar(manual.obtenerMovimientosOptimos() >= manual.obtenerNivel().obtenerDistanciaMinima(),
                  "Nivel " + std::to_string(n) + ": tablero cumple distancia minima (" +
                  std::to_string(manual.obtenerMovimientosOptimos()) + ")");
        int usos = 0;
        while (!manual.estaTerminado() && usos < 500) {
            if (!manual.pedirSugerencia()) {
                // sin sugerencias: se resuelve con la traza completa
                std::vector<Tablero> t2 = buscador.resolver(manual.obtenerTablero(), manual.obtenerMeta());
                for (size_t i = 1; i < t2.size(); ++i) manual.procesarClic(t2[i - 1].buscarHueco() == -1 ? 0 : t2[i].buscarHueco());
                break;
            }
            manual.procesarClic(manual.obtenerPosicionSugerida());
            ++usos;
        }
        verificar(manual.haGanado(), "Nivel " + std::to_string(n) + ": partida ganada, puntos = " +
                  std::to_string(manual.calcularPuntosObtenidos()));
    }

    // Modo inteligente
    ModoInteligente inteligente;
    inteligente.iniciar();
    verificar(inteligente.calcularSolucion(), "Modo inteligente: solucion calculada");
    while (inteligente.avanzarPaso()) {}
    verificar(inteligente.estaTerminado() && inteligente.obtenerTableroDelPaso() == inteligente.obtenerMeta(),
              "Modo inteligente: ultimo paso es la meta");
    inteligente.intercambiarCasillasMeta(0, 1);
    verificar(!inteligente.calcularSolucion() && !inteligente.obtenerMotivoError().empty(),
              "Modo inteligente: rechaza meta inalcanzable con mensaje");

    // Puntuaciones
    std::remove("prueba_puntos.txt");
    GestorPuntuaciones gestor("prueba_puntos.txt");
    verificar(!gestor.cargar(), "Archivo inexistente no truena (cargar devuelve false)");
    gestor.registrarPuntos("Ana", 50);
    gestor.registrarPuntos("Beto", 120);
    gestor.registrarPuntos("ana", 100);
    verificar(gestor.guardar(), "Guardar puntuaciones");
    GestorPuntuaciones lector("prueba_puntos.txt");
    lector.cargar();
    std::vector<Jugador> reporte = lector.obtenerReporteOrdenado();
    verificar(reporte.size() == 2 && reporte[0].obtenerAlias() == "Ana" && reporte[0].obtenerPuntos() == 150,
              "Puntos acumulados por alias y orden descendente");
    std::remove("prueba_puntos.txt");

    std::cout << (fallos == 0 ? "\nTODAS LAS PRUEBAS PASARON\n" : "\nHAY FALLOS\n");
    return fallos;
}
