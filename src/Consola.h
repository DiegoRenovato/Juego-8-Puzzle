// Consola.h
// Interfaz de texto: menus y captura de datos con validacion.
#pragma once
#include <string>
#include "GestorPuntuaciones.h"
#include "ModoInteligente.h"
#include "ModoManual.h"

/**
 * Clase Consola
 * Muestra los menus, lee las opciones del usuario y conecta la entrada con los modos de juego.
 */
class Consola {
private:
    GestorPuntuaciones puntuaciones;

    // Muestra un mensaje y lee una linea (sin espacios en los extremos).
    static std::string leerLinea(const std::string& mensaje);

    // Pide un numero entero dentro de un rango hasta que sea valido.
    static int leerEntero(const std::string& mensaje, int minimo, int maximo);

    // Dibuja un tablero 3x3 en texto.
    static void dibujarTablero(const Tablero& tablero);

    // Un alias valido tiene de 1 a 12 letras, numeros o guion bajo.
    static bool aliasValido(const std::string& alias);
    std::string pedirAlias();
    void jugarManual();
    void jugarInteligente();
    void mostrarSolucion(ModoInteligente& modo);
    void mostrarReporte();

public:
    Consola();
    void ejecutar();    // ciclo del menu principal
};
