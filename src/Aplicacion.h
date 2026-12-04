// Aplicacion.h
// Interfaz grafica (SFML 3) con el tema "Invierno": menus, pantallas y eventos.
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
    MenuPrincipal, PedirAlias, SeleccionNivel, JuegoManual,
    ConfigInteligente, SolucionInteligente, Reporte
};

// Acciones que puede disparar un boton
enum class Accion {
    IrManual, IrInteligente, IrReporte, Salir,
    ConfirmarAlias, ElegirNivelUno, ElegirNivelDos, VolverMenu,
    NuevoJuego, Sugerir,
    InicioAleatorio, MetaClasica, Resolver, VolverConfig,
    PasoAnterior, PasoSiguiente, Reproducir
};

enum class EstiloBoton { Primario, Secundario, Chip };
enum class Alineacion { Izquierda, Centro, Derecha };

// Boton rectangular con esquinas redondeadas
struct Boton {
    sf::FloatRect area;
    std::string etiqueta;
    Accion accion;
    bool habilitado;
    EstiloBoton estilo;
};

/**
 * Clase Aplicacion
 * Controla la ventana, dibuja cada pantalla y conecta los clics con los modos de juego.
 */
class Aplicacion {
private:
    sf::RenderWindow ventana;
    sf::Font fuente;                    // texto normal
    sf::Font fuenteNegrita;             // titulos y numeros
    bool fuenteCargada;
    bool fuenteNegritaCargada;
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

    static sf::ContextSettings crearAjustesGraficos();

    // --- Utilidades de dibujo ---
    bool cargarFuentes();
    void dibujarTexto(const std::string& contenido, float x, float yCentro, unsigned int tamanio,
                      sf::Color color, Alineacion alineacion = Alineacion::Izquierda,
                      bool negrita = false, float espaciado = 1.f);
    float medirAncho(const std::string& contenido, unsigned int tamanio, bool negrita);
    void dibujarRectRedondeado(sf::FloatRect area, float radio, sf::Color relleno,
                               sf::Color borde = sf::Color::Transparent, float grosor = 0.f);
    void dibujarCirculo(float cx, float cy, float radio, sf::Color relleno);
    void dibujarFlecha(float cx, float cy);
    void dibujarBoton(const Boton& boton);
    void dibujarTablero(const Tablero& tablero, float x, float y, float lado, bool conMarco,
                        float margenInterno, float separacion, int resaltada = -1, int seleccionada = -1);
    void dibujarEncabezado(const std::string& titulo, const std::string& subtitulo);
    void dibujarChip(const std::string& texto);
    void dibujarBarraMensaje(float yCentro, bool centrada, const std::string& textoPorDefecto);
    void dibujarTarjetaDato(float x, float y, float ancho, const std::string& etiqueta,
                            const std::string& valor);
    static std::vector<std::string> dividirEnLineas(const std::string& texto, std::size_t maximo);

    // --- Pantallas ---
    void dibujarMenu();
    void dibujarAlias();
    void dibujarSeleccionNivel();
    void dibujarJuegoManual();
    void dibujarConfigInteligente();
    void dibujarSolucion();
    void dibujarReporte();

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
    int calcularCasilla(sf::Vector2f punto, float x, float y, float lado,
                        float margenInterno, float separacion) const;
    void mostrarMensaje(const std::string& texto, bool esError);
    void actualizar();
    void ajustarVista();    // escala el contenido al tamaño actual de la ventana
    void dibujar();

    static Boton crearBoton(float x, float y, float ancho, float alto, const std::string& etiqueta,
                            Accion accion, EstiloBoton estilo, bool habilitado = true);

public:
    Aplicacion();
    bool inicializar();     // carga recursos; false si falta la fuente
    void ejecutar();        // ciclo principal
};
