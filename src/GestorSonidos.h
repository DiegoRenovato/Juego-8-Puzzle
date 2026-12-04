// GestorSonidos.h
// Efectos de sonido generados por codigo (no requiere archivos de audio).
#pragma once
#include <SFML/Audio.hpp>
#include <optional>
#include <utility>
#include <vector>

/**
 * Clase GestorSonidos
 * Crea tonos sinusoidales en memoria y los reproduce con SFML Audio.
 */
class GestorSonidos {
private:
    sf::SoundBuffer bufferMovimiento;
    sf::SoundBuffer bufferVictoria;
    sf::SoundBuffer bufferError;
    std::optional<sf::Sound> sonidoMovimiento;   // sf::Sound no tiene constructor vacio en SFML 3
    std::optional<sf::Sound> sonidoVictoria;
    std::optional<sf::Sound> sonidoError;

    // Llena un buffer con una secuencia de notas (frecuencia en Hz, duracion en segundos).
    static bool generarTonos(sf::SoundBuffer& buffer,
                             const std::vector<std::pair<double, double>>& notas);

public:
    GestorSonidos();
    GestorSonidos(const GestorSonidos&) = delete;               // los Sound apuntan a los buffers
    GestorSonidos& operator=(const GestorSonidos&) = delete;

    void reproducirMovimiento();
    void reproducirVictoria();
    void reproducirError();
};
