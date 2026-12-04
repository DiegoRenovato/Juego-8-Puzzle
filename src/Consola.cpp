// Consola.cpp
#include "Consola.h"
#include <cctype>
#include <iomanip>
#include <iostream>
#include <vector>

namespace {
    // Se lanza cuando se cierra la entrada estandar (fin de archivo).
    struct FinDeEntrada {};

    // Convierte un texto completo en entero; false si tiene otros caracteres.
    bool convertirEntero(const std::string& texto, int& valor) {
        try {
            std::size_t usados = 0;
            valor = std::stoi(texto, &usados);
            return usados == texto.size();
        } catch (...) {
            return false;
        }
    }

    std::string aMinusculas(std::string texto) {
        for (char& c : texto) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        return texto;
    }
}

Consola::Consola()
    : puntuaciones("puntuaciones.txt")
{}

std::string Consola::leerLinea(const std::string& mensaje) {
    std::cout << mensaje << std::flush;
    std::string linea;
    if (!std::getline(std::cin, linea)) throw FinDeEntrada();
    std::size_t inicio = linea.find_first_not_of(" \t\r");
    if (inicio == std::string::npos) return "";
    std::size_t fin = linea.find_last_not_of(" \t\r");
    return linea.substr(inicio, fin - inicio + 1);
}

int Consola::leerEntero(const std::string& mensaje, int minimo, int maximo) {
    while (true) {
        int valor = 0;
        if (convertirEntero(leerLinea(mensaje), valor) && valor >= minimo && valor <= maximo) return valor;
        std::cout << "Entrada no válida. Escribe un número entre " << minimo << " y " << maximo << ".\n";
    }
}

void Consola::dibujarTablero(const Tablero& tablero) {
    const std::string separador = "+---+---+---+\n";
    for (int fila = 0; fila < Tablero::LADO; ++fila) {
        std::cout << separador;
        for (int columna = 0; columna < Tablero::LADO; ++columna) {
            int valor = tablero.obtenerValor(fila * Tablero::LADO + columna);
            std::cout << "| " << (valor == 0 ? std::string(" ") : std::to_string(valor)) << " ";
        }
        std::cout << "|\n";
    }
    std::cout << separador;
}

bool Consola::aliasValido(const std::string& alias) {
    if (alias.empty() || alias.size() > 12) return false;
    for (char c : alias) {
        if (!std::isalnum(static_cast<unsigned char>(c)) && c != '_') return false;
    }
    return true;
}

std::string Consola::pedirAlias() {
    while (true) {
        std::string alias = leerLinea("\nAlias (letras, números y _ ; máximo 12): ");
        if (aliasValido(alias)) return alias;
        std::cout << "Alias no válido.\n";
    }
}

// Muestra las reglas de cada nivel y devuelve el elegido.
std::unique_ptr<Nivel> Consola::elegirNivel() {
    NivelUno uno;
    NivelDos dos;
    const Nivel* niveles[2] = {&uno, &dos};
    std::cout << "\n";
    for (int i = 0; i < 2; ++i) {
        std::cout << (i + 1) << ". " << niveles[i]->obtenerNombre() << "\n";
        for (const std::string& regla : niveles[i]->obtenerReglas()) std::cout << "   - " << regla << "\n";
    }
    int opcion = leerEntero("Elige el nivel (1-2): ", 1, 2);
    if (opcion == 1) return std::make_unique<NivelUno>();
    return std::make_unique<NivelDos>();
}

// Partida manual: el jugador escribe el numero de la ficha que quiere mover.
void Consola::jugarManual() {
    std::string alias = pedirAlias();
    ModoManual modo(elegirNivel());
    modo.iniciar();
    bool puntosRegistrados = false;

    while (true) {
        std::cout << "\n";
        dibujarTablero(modo.obtenerTablero());
        std::cout << "Movimientos: " << modo.obtenerMovimientos();
        if (modo.obtenerLimiteMovimientos() > 0) std::cout << " / " << modo.obtenerLimiteMovimientos();
        int restantes = modo.obtenerSugerenciasRestantes();
        if (restantes < 0) std::cout << "   Sugerencias usadas: " << modo.obtenerSugerenciasUsadas();
        else std::cout << "   Sugerencias restantes: " << restantes;
        std::cout << "\n";

        std::string opciones;
        if (modo.estaTerminado()) {
            opciones = "n = nuevo juego, m = menú: ";
        } else {
            opciones = "Ficha a mover (1-8)";
            opciones += ", s = sugerir";
            opciones += ", n = nuevo juego, m = menú: ";
        }
        std::string comando = aMinusculas(leerLinea(opciones));

        if (comando == "m") {
            return;
        } else if (comando == "n") {
            modo.iniciar();
            puntosRegistrados = false;
        } else if (comando == "s") {
            if (modo.pedirSugerencia()) {
                int ficha = modo.obtenerTablero().obtenerValor(modo.obtenerPosicionSugerida());
                std::cout << "Pista: desliza el " << ficha << " hacia el espacio libre.\n";
            } else {
                std::cout << "No hay sugerencias disponibles.\n";
            }
        } else {
            int ficha = 0;
            if (modo.estaTerminado()) {
                std::cout << "La partida ya terminó.\n";
            } else if (!convertirEntero(comando, ficha) || ficha < 1 || ficha > 8) {
                std::cout << "Opción no válida.\n";
            } else if (!modo.procesarClic(modo.obtenerTablero().obtenerPosicionDeValor(ficha))) {
                std::cout << "Esa ficha no está junto al espacio libre.\n";
            } else if (modo.haGanado()) {
                if (!puntosRegistrados) {
                    int puntos = modo.calcularPuntosObtenidos();
                    puntuaciones.cargar();
                    puntuaciones.registrarPuntos(alias, puntos);
                    if (!puntuaciones.guardar()) std::cout << "No se pudo guardar el archivo de puntuaciones.\n";
                    puntosRegistrados = true;
                    std::cout << "\n";
                    dibujarTablero(modo.obtenerTablero());
                    std::cout << "¡Ganaste en " << modo.obtenerMovimientos() << " movimientos! +" << puntos
                              << " puntos (mínimo: " << modo.obtenerMovimientosOptimos() << ").\n";
                }
            } else if (modo.haPerdido()) {
                std::cout << "Alcanzaste el límite de movimientos. Partida perdida (0 puntos).\n";
            }
        }
    }
}

// Modo inteligente: se editan el inicio y la meta y A* calcula la solucion.
void Consola::jugarInteligente() {
    ModoInteligente modo;
    modo.iniciar();

    while (true) {
        std::cout << "\n--- Modo inteligente ---\nInicio:\n";
        dibujarTablero(modo.obtenerInicio());
        std::cout << "Meta:\n";
        dibujarTablero(modo.obtenerMeta());
        std::cout << "1. Intercambiar dos casillas del inicio\n"
                     "2. Intercambiar dos casillas de la meta\n"
                     "3. Inicio aleatorio\n"
                     "4. Meta clásica\n"
                     "5. Resolver con A*\n"
                     "0. Volver\n";
        int opcion = leerEntero("Opción: ", 0, 5);

        if (opcion == 0) {
            return;
        } else if (opcion == 1 || opcion == 2) {
            int primera = leerEntero("Primera casilla (1-9, por filas): ", 1, 9);
            int segunda = leerEntero("Segunda casilla (1-9, por filas): ", 1, 9);
            if (opcion == 1) modo.intercambiarCasillasInicio(primera - 1, segunda - 1);
            else modo.intercambiarCasillasMeta(primera - 1, segunda - 1);
        } else if (opcion == 3) {
            modo.generarInicioAleatorio();
        } else if (opcion == 4) {
            modo.restablecerMetaClasica();
        } else if (modo.calcularSolucion()) {
            mostrarSolucion(modo);
        } else {
            std::cout << modo.obtenerMotivoError() << "\n";
        }
    }
}

// Recorre la traza de la solucion un paso a la vez.
void Consola::mostrarSolucion(ModoInteligente& modo) {
    std::cout << "\nSolución óptima: " << modo.obtenerTotalPasos() << " movimientos.\n";
    while (true) {
        std::cout << "\nPaso " << modo.obtenerPasoActual() << " de " << modo.obtenerTotalPasos() << "\n";
        dibujarTablero(modo.obtenerTableroDelPaso());
        if (modo.estaTerminado()) {
            std::cout << "¡Meta alcanzada!\n";
            return;
        }
        std::string respuesta = aMinusculas(leerLinea("Enter = siguiente paso, q = salir: "));
        if (respuesta == "q") return;
        modo.avanzarPaso();
    }
}

// Lista de jugadores de mayor a menor puntuacion.
void Consola::mostrarReporte() {
    puntuaciones.cargar();
    std::vector<Jugador> reporte = puntuaciones.obtenerReporteOrdenado();
    std::cout << "\n--- Reporte de puntuaciones ---\n";
    if (reporte.empty()) {
        std::cout << "Aún no hay puntuaciones registradas.\n";
        return;
    }
    std::cout << std::left << std::setw(4) << "#" << std::setw(16) << "Alias" << std::setw(10) << "Puntos"
              << "Última partida\n";
    for (std::size_t i = 0; i < reporte.size(); ++i) {
        std::cout << std::left << std::setw(4) << (i + 1) << std::setw(16) << reporte[i].obtenerAlias()
                  << std::setw(10) << reporte[i].obtenerPuntos() << reporte[i].obtenerFecha() << "\n";
    }
}

void Consola::ejecutar() {
    const int opcionMaxima = 3;
    try {
        while (true) {
            std::cout << "\n=== 8-PUZZLE ===\n1. Modo manual\n";
            std::cout << "2. Modo inteligente\n";
            std::cout << "3. Reporte de puntuaciones\n";
            std::cout << "0. Salir\n";
            int opcion = leerEntero("Opción: ", 0, opcionMaxima);

            if (opcion == 0) return;
            if (opcion == 1) jugarManual();
            if (opcion == 2) jugarInteligente();
            if (opcion == 3) mostrarReporte();
        }
    } catch (const FinDeEntrada&) {
        std::cout << "\n";
    }
}
