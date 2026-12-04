// Aplicacion.h
// Interfaz grafica (SFML 3): menus, pantallas y manejo de eventos.
#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <string>
#include <vector>
#include "GestorPuntuaciones.h"
#include "GestorSonidos.h"
#include "ModoInteligente.h"
#include "ModoManual.h"
#include "Nivel.h"

// Pantallas del programa
enum class Pantalla {
    MenuPrincipal,
    PedirAlias,
    SeleccionNivel,
    JuegoManual,
    ConfigInteligente,
    SolucionInteligente,
    Reporte
};

// Acciones que puede disparar un boton
enum class Accion {
    IrManual, IrInteligente, IrReporte, Salir,
    ConfirmarAlias, ElegirNivelUno, ElegirNivelDos, VolverMenu,
    NuevoJuego, Sugerir,
    InicioAleatorio, MetaClasica, Resolver, VolverConfig,
    PasoAnterior, PasoSiguiente, Reproducir
};

// Boton rectangular con texto
struct Boton {
    sf::FloatRect area;
    std::string etiqueta;
    Accion accion;
    bool habilitado;
};

/**
 * Clase Aplicacion
 * Controla la ventana, dibuja cada pantalla y conecta los clics con los modos de juego.
 */
class Aplicacion {
private:
    sf::RenderWindow ventana;
    sf::Font fuente;
    bool fuenteCargada;
    GestorSonidos sonidos;
    GestorPuntuaciones puntuaciones;
    std::unique_ptr<ModoManual> modoManual;
    std::unique_ptr<ModoInteligente> modoInteligente;
    NivelUno nivelUno;                  // solo para mostrar sus reglas en el menu
    NivelDos nivelDos;
    Pantalla pantalla;
    std::string alias;
    std::string mensaje;
    bool mensajeEsError;
    int tableroSeleccionado;            // 0 = inicio, 1 = meta, -1 = ninguno (edicion)
    int casillaSeleccionada;
    bool reproduccionAutomatica;
    sf::Clock relojReproduccion;
    bool puntosRegistrados;

    // --- Utilidades de dibujo ---
    bool cargarFuente();
    void dibujarTexto(const std::string& contenido, float x, float y, unsigned int tamanio,
                      sf::Color color, bool centrado = false);
    void dibujarBoton(const Boton& boton);
    void dibujarTablero(const Tablero& tablero, float x, float y, float tamCasilla,
                        int resaltada = -1, int seleccionada = -1);
    static std::vector<std::string> dividirEnLineas(const std::string& texto, std::size_t maximo);

    // --- Pantallas ---
    void dibujarMenu();
    void dibujarAlias();
    void dibujarSeleccionNivel();
    void dibujarJuegoManual();
    void dibujarConfigInteligente();
    void dibujarSolucion();
    void dibujarReporte();
    void dibujarMensaje(float x, float y, bool centrado);

    // --- Logica de interfaz ---
    std::vector<Boton> obtenerBotones() const;
    void ejecutarAccion(Accion accion);
    void manejarEvento(const sf::Event& evento);
    void manejarClic(sf::Vector2f posicion);
    void manejarTexto(char32_t unicode);
    void manejarTecla(sf::Keyboard::Key tecla);
    void clicEnJuegoManual(sf::Vector2f posicion);
    void clicEnConfiguracion(sf::Vector2f posicion);
    void revisarFinDePartida();
    int calcularCasilla(sf::Vector2f punto, float x, float y, float tamCasilla) const;
    void mostrarMensaje(const std::string& texto, bool esError);
    void actualizar();
    void dibujar();

    static Boton crearBoton(float x, float y, float ancho, float alto,
                            const std::string& etiqueta, Accion accion, bool habilitado = true);

public:
    Aplicacion();
    bool inicializar();     // carga recursos; false si falta la fuente
    void ejecutar();        // ciclo principal
};
