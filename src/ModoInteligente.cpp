// ModoInteligente.cpp
#include "ModoInteligente.h"

ModoInteligente::ModoInteligente() : pasoActual(0), solucionCalculada(false) {}

// Descarta la solucion calculada (el inicio o la meta cambiaron).
void ModoInteligente::invalidarSolucion() {
    traza.clear();
    pasoActual = 0;
    solucionCalculada = false;
}

void ModoInteligente::iniciar() {
    tableroMeta = Tablero();
    generarInicioAleatorio();
}

// Parte de la meta y aplica movimientos legales: asi siempre es resoluble.
void ModoInteligente::generarInicioAleatorio() {
    do {
        tableroActual = tableroMeta;
        tableroActual.mezclarAleatorio(40);
    } while (tableroActual == tableroMeta);
    invalidarSolucion();
}

void ModoInteligente::restablecerMetaClasica() {
    tableroMeta = Tablero();
    invalidarSolucion();
}

void ModoInteligente::intercambiarCasillasInicio(int posicionA, int posicionB) {
    tableroActual.intercambiarCasillas(posicionA, posicionB);
    invalidarSolucion();
}

void ModoInteligente::intercambiarCasillasMeta(int posicionA, int posicionB) {
    tableroMeta.intercambiarCasillas(posicionA, posicionB);
    invalidarSolucion();
}

// Valida las capturas y busca la solucion optima con A*.
bool ModoInteligente::calcularSolucion() {
    invalidarSolucion();
    motivoError.clear();

    if (!tableroActual.esValido() || !tableroMeta.esValido()) {
        motivoError = "Los tableros deben tener las fichas 1-8 y un espacio, sin repetir.";
        return false;
    }
    if (!tableroActual.esResolubleHacia(tableroMeta)) {
        motivoError = "Esa meta no es alcanzable desde el inicio. Intercambia dos fichas de la meta.";
        return false;
    }
    traza = buscador.resolver(tableroActual, tableroMeta);
    if (traza.empty()) {
        motivoError = "No se encontró una solución.";
        return false;
    }
    pasoActual = 0;
    solucionCalculada = true;
    return true;
}

bool ModoInteligente::avanzarPaso() {
    if (!solucionCalculada || pasoActual + 1 >= traza.size()) return false;
    ++pasoActual;
    return true;
}

bool ModoInteligente::retrocederPaso() {
    if (!solucionCalculada || pasoActual == 0) return false;
    --pasoActual;
    return true;
}

// Un clic en el tablero de la solucion equivale a avanzar un paso.
bool ModoInteligente::procesarClic(int) { return avanzarPaso(); }

bool ModoInteligente::estaTerminado() const {
    return solucionCalculada && pasoActual + 1 >= traza.size();
}

std::string ModoInteligente::obtenerEstado() const {
    if (!solucionCalculada) return "Configura inicio y meta";
    return "Paso " + std::to_string(pasoActual) + " de " + std::to_string(traza.size() - 1);
}

const Tablero& ModoInteligente::obtenerInicio() const { return tableroActual; }

const Tablero& ModoInteligente::obtenerTableroDelPaso() const {
    return solucionCalculada ? traza[pasoActual] : tableroActual;
}

// La pieza movida en un paso ahora esta donde estaba el hueco en el paso anterior.
int ModoInteligente::obtenerPosicionPiezaMovida() const {
    if (!solucionCalculada || pasoActual == 0) return -1;
    return traza[pasoActual - 1].buscarHueco();
}

size_t ModoInteligente::obtenerPasoActual() const { return pasoActual; }

size_t ModoInteligente::obtenerTotalPasos() const {
    return solucionCalculada ? traza.size() - 1 : 0;
}

bool ModoInteligente::haySolucion() const { return solucionCalculada; }
const std::string& ModoInteligente::obtenerMotivoError() const { return motivoError; }
