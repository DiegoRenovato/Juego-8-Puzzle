// GestorSonidos.cpp
#include "GestorSonidos.h"
#include <cmath>
#include <cstdint>

// Convierte cada nota en muestras de 16 bits con un desvanecimiento al final.
bool GestorSonidos::generarTonos(sf::SoundBuffer& buffer,
                                 const std::vector<std::pair<double, double>>& notas) {
    const unsigned int frecuenciaMuestreo = 44100;
    const double pi = 3.14159265358979323846;
    std::vector<std::int16_t> muestras;

    for (const auto& nota : notas) {
        std::size_t cantidad = static_cast<std::size_t>(nota.second * frecuenciaMuestreo);
        for (std::size_t i = 0; i < cantidad; ++i) {
            double tiempo = static_cast<double>(i) / frecuenciaMuestreo;
            double envolvente = 1.0 - static_cast<double>(i) / static_cast<double>(cantidad);
            double valor = std::sin(2.0 * pi * nota.first * tiempo) * envolvente * 0.35;
            muestras.push_back(static_cast<std::int16_t>(valor * 32767.0));
        }
    }
    if (muestras.empty()) return false;
    return buffer.loadFromSamples(muestras.data(), muestras.size(), 1, frecuenciaMuestreo,
                                  {sf::SoundChannel::Mono});
}

// Crea los tres efectos: movimiento (tono corto), victoria (arpegio) y error (tono grave).
GestorSonidos::GestorSonidos() {
    if (generarTonos(bufferMovimiento, {{660.0, 0.07}})) sonidoMovimiento.emplace(bufferMovimiento);
    if (generarTonos(bufferVictoria, {{523.25, 0.15}, {659.25, 0.15}, {783.99, 0.15}, {1046.5, 0.35}}))
        sonidoVictoria.emplace(bufferVictoria);
    if (generarTonos(bufferError, {{180.0, 0.18}})) sonidoError.emplace(bufferError);
}

void GestorSonidos::reproducirMovimiento() { if (sonidoMovimiento) sonidoMovimiento->play(); }
void GestorSonidos::reproducirVictoria() { if (sonidoVictoria) sonidoVictoria->play(); }
void GestorSonidos::reproducirError() { if (sonidoError) sonidoError->play(); }
