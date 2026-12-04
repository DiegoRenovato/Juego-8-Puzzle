// Tablero.cpp
#include "Tablero.h"
#include <algorithm>
#include <cstdlib>
#include <random>

// Estado meta clasico: fichas 1..8 en orden y el hueco al final.
Tablero::Tablero() {
    for (int i = 0; i < TOTAL - 1; ++i) {
        casillas[i] = i + 1;
    }
    casillas[TOTAL - 1] = 0;
}

// Copia los valores recibidos en las casillas.
Tablero::Tablero(const std::array<int, TOTAL>& valores) : casillas(valores) {}

// Regresa la ficha de una posicion o -1 si la posicion es invalida.
int Tablero::obtenerValor(int posicion) const {
    if (posicion < 0 || posicion >= TOTAL) return -1;
    return casillas[posicion];
}

// Recorre el tablero buscando la ficha pedida.
int Tablero::obtenerPosicionDeValor(int valor) const {
    for (int i = 0; i < TOTAL; ++i) {
        if (casillas[i] == valor) return i;
    }
    return -1;
}

// El hueco es la ficha con valor 0.
int Tablero::buscarHueco() const {
    return obtenerPosicionDeValor(0);
}

// Intercambia dos casillas solo si ambas posiciones existen.
void Tablero::intercambiarCasillas(int posicionA, int posicionB) {
    if (posicionA < 0 || posicionA >= TOTAL || posicionB < 0 || posicionB >= TOTAL) return;
    std::swap(casillas[posicionA], casillas[posicionB]);
}

// Dos posiciones son adyacentes si la suma de diferencias de fila y columna es 1.
bool Tablero::sonAdyacentes(int posicionA, int posicionB) {
    if (posicionA < 0 || posicionA >= TOTAL || posicionB < 0 || posicionB >= TOTAL) return false;
    int diferenciaFilas = std::abs(posicionA / LADO - posicionB / LADO);
    int diferenciaColumnas = std::abs(posicionA % LADO - posicionB % LADO);
    return diferenciaFilas + diferenciaColumnas == 1;
}

// Una pieza se puede mover si esta pegada al espacio libre.
bool Tablero::puedeMoverse(int posicionPieza) const {
    return sonAdyacentes(posicionPieza, buscarHueco());
}

// Desliza la pieza hacia el hueco (intercambia ambas casillas).
bool Tablero::moverPieza(int posicionPieza) {
    if (!puedeMoverse(posicionPieza)) return false;
    int hueco = buscarHueco();
    std::swap(casillas[posicionPieza], casillas[hueco]);
    return true;
}

// Cada pieza vecina del hueco genera un estado sucesor.
std::vector<Tablero> Tablero::obtenerVecinos() const {
    std::vector<Tablero> vecinos;
    int hueco = buscarHueco();
    for (int posicion = 0; posicion < TOTAL; ++posicion) {
        if (sonAdyacentes(posicion, hueco)) {
            Tablero vecino(*this);
            vecino.moverPieza(posicion);
            vecinos.push_back(vecino);
        }
    }
    return vecinos;
}

// Marca cada valor visto; si aparece fuera de rango o repetido, no es valido.
bool Tablero::esValido() const {
    std::array<bool, TOTAL> visto{};
    for (int valor : casillas) {
        if (valor < 0 || valor >= TOTAL || visto[valor]) return false;
        visto[valor] = true;
    }
    return true;
}

// Cuenta pares (i<j) con ficha[i] > ficha[j], ignorando el hueco.
int Tablero::contarInversiones() const {
    int inversiones = 0;
    for (int i = 0; i < TOTAL; ++i) {
        for (int j = i + 1; j < TOTAL; ++j) {
            if (casillas[i] != 0 && casillas[j] != 0 && casillas[i] > casillas[j]) {
                ++inversiones;
            }
        }
    }
    return inversiones;
}

// En un tablero de ancho impar, dos estados son alcanzables entre si
// cuando la paridad de sus inversiones es la misma.
bool Tablero::esResolubleHacia(const Tablero& meta) const {
    if (!esValido() || !meta.esValido()) return false;
    return contarInversiones() % 2 == meta.contarInversiones() % 2;
}

// Aplica movimientos legales al azar, evitando deshacer el movimiento anterior.
void Tablero::mezclarAleatorio(int cantidadMovimientos) {
    static std::mt19937 generador{std::random_device{}()};  // variable local estatica (no global)
    int huecoAnterior = -1;
    for (int i = 0; i < cantidadMovimientos; ++i) {
        int hueco = buscarHueco();
        std::vector<int> candidatas;
        for (int posicion = 0; posicion < TOTAL; ++posicion) {
            if (sonAdyacentes(posicion, hueco) && posicion != huecoAnterior) {
                candidatas.push_back(posicion);
            }
        }
        std::uniform_int_distribution<int> distribucion(0, static_cast<int>(candidatas.size()) - 1);
        moverPieza(candidatas[distribucion(generador)]);
        huecoAnterior = hueco;
    }
}

// Convierte las 9 fichas en un texto de 9 caracteres.
std::string Tablero::generarClave() const {
    std::string clave;
    for (int valor : casillas) {
        clave.push_back(static_cast<char>('0' + valor));
    }
    return clave;
}

bool Tablero::operator==(const Tablero& otro) const { return casillas == otro.casillas; }
bool Tablero::operator!=(const Tablero& otro) const { return !(*this == otro); }
