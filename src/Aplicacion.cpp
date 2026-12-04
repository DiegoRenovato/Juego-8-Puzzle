// Aplicacion.cpp
#include "Aplicacion.h"
#include <cctype>
#include <optional>
#include <sstream>

namespace {
    // Medidas de la interfaz (constantes, no variables globales)
    constexpr unsigned int ANCHO_VENTANA = 900;
    constexpr unsigned int ALTO_VENTANA = 640;

    constexpr float MANUAL_X = 40.f, MANUAL_Y = 120.f, MANUAL_TAM = 150.f;                 // tablero del modo manual
    constexpr float CONFIG_INICIO_X = 60.f, CONFIG_META_X = 570.f;                         // tableros de configuracion
    constexpr float CONFIG_Y = 170.f, CONFIG_TAM = 90.f;
    constexpr float SOLUCION_X = 40.f, SOLUCION_Y = 120.f, SOLUCION_TAM = 150.f;           // tablero de la solucion
    constexpr float MINI_X = 540.f, MINI_Y = 258.f, MINI_TAM = 46.f;                       // tablero meta pequeño
    constexpr std::size_t MAX_ALIAS = 12;

    const sf::Color COLOR_FONDO(28, 32, 44);
    const sf::Color COLOR_TEXTO(235, 238, 245);
    const sf::Color COLOR_TITULO(240, 190, 60);
    const sf::Color COLOR_TENUE(150, 158, 180);
    const sf::Color COLOR_ERROR(240, 100, 100);
    const sf::Color COLOR_EXITO(110, 220, 130);
}

// ----------------------------------------------------------------------
// Construccion e inicializacion
// ----------------------------------------------------------------------

Aplicacion::Aplicacion()
    : ventana(sf::VideoMode({ANCHO_VENTANA, ALTO_VENTANA}), "8-Puzzle con A* - Estructuras de Datos II",
              sf::Style::Titlebar | sf::Style::Close),
      fuenteCargada(false), puntuaciones("puntuaciones.txt"),
      pantalla(Pantalla::MenuPrincipal), mensajeEsError(false),
      tableroSeleccionado(-1), casillaSeleccionada(-1),
      reproduccionAutomatica(false), puntosRegistrados(false) {
    ventana.setFramerateLimit(60);
}

// Intenta abrir una fuente local y luego fuentes comunes del sistema.
bool Aplicacion::cargarFuente() {
    const std::vector<std::string> rutas = {
        "assets/fuente.ttf",
        "C:/Windows/Fonts/segoeui.ttf",
        "C:/Windows/Fonts/arial.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/TTF/DejaVuSans.ttf",
        "/System/Library/Fonts/Supplemental/Arial.ttf"
    };
    for (const std::string& ruta : rutas) {
        if (fuente.openFromFile(ruta)) return true;
    }
    return false;
}

bool Aplicacion::inicializar() {
    fuenteCargada = cargarFuente();
    puntuaciones.cargar();      // si el archivo aun no existe no pasa nada
    return fuenteCargada;
}

// ----------------------------------------------------------------------
// Utilidades de dibujo
// ----------------------------------------------------------------------

// Dibuja texto UTF-8. Si centrado es true, (x, y) es el centro del texto.
void Aplicacion::dibujarTexto(const std::string& contenido, float x, float y, unsigned int tamanio,
                              sf::Color color, bool centrado) {
    sf::Text texto(fuente, sf::String::fromUtf8(contenido.begin(), contenido.end()), tamanio);
    texto.setFillColor(color);
    if (centrado) {
        sf::FloatRect caja = texto.getLocalBounds();
        texto.setOrigin({caja.position.x + caja.size.x / 2.f, caja.position.y + caja.size.y / 2.f});
    }
    texto.setPosition({x, y});
    ventana.draw(texto);
}

// Boton con efecto al pasar el mouse y aspecto apagado si esta deshabilitado.
void Aplicacion::dibujarBoton(const Boton& boton) {
    sf::Vector2f raton(sf::Mouse::getPosition(ventana));
    bool encima = boton.habilitado && boton.area.contains(raton);

    sf::RectangleShape forma(boton.area.size);
    forma.setPosition(boton.area.position);
    if (!boton.habilitado) forma.setFillColor(sf::Color(55, 58, 70));
    else if (encima) forma.setFillColor(sf::Color(95, 125, 190));
    else forma.setFillColor(sf::Color(70, 95, 150));
    forma.setOutlineThickness(2.f);
    forma.setOutlineColor(sf::Color(25, 30, 45));
    ventana.draw(forma);

    dibujarTexto(boton.etiqueta, boton.area.position.x + boton.area.size.x / 2.f,
                 boton.area.position.y + boton.area.size.y / 2.f, 20,
                 boton.habilitado ? COLOR_TEXTO : COLOR_TENUE, true);
}

// Dibuja las 9 casillas. 'resaltada' se pinta en amarillo; 'seleccionada' lleva borde verde.
void Aplicacion::dibujarTablero(const Tablero& tablero, float x, float y, float tamCasilla,
                                int resaltada, int seleccionada) {
    for (int posicion = 0; posicion < Tablero::TOTAL; ++posicion) {
        float cx = x + static_cast<float>(posicion % Tablero::LADO) * tamCasilla;
        float cy = y + static_cast<float>(posicion / Tablero::LADO) * tamCasilla;
        int valor = tablero.obtenerValor(posicion);

        sf::RectangleShape casilla(sf::Vector2f(tamCasilla - 6.f, tamCasilla - 6.f));
        casilla.setPosition({cx + 3.f, cy + 3.f});
        casilla.setOutlineThickness(2.f);
        if (valor == 0) {
            casilla.setFillColor(sf::Color(40, 45, 60));
            casilla.setOutlineColor(sf::Color(65, 72, 95));
        } else if (posicion == resaltada) {
            casilla.setFillColor(sf::Color(240, 190, 60));
            casilla.setOutlineColor(sf::Color(255, 230, 140));
        } else {
            casilla.setFillColor(sf::Color(60, 110, 190));
            casilla.setOutlineColor(sf::Color(110, 160, 235));
        }
        if (posicion == seleccionada) {
            casilla.setOutlineThickness(4.f);
            casilla.setOutlineColor(COLOR_EXITO);
        }
        ventana.draw(casilla);

        if (valor != 0) {
            sf::Color colorNumero = (posicion == resaltada) ? sf::Color(40, 40, 40) : COLOR_TEXTO;
            dibujarTexto(std::to_string(valor), cx + tamCasilla / 2.f, cy + tamCasilla / 2.f,
                         static_cast<unsigned int>(tamCasilla * 0.5f), colorNumero, true);
        }
    }
}

// Parte un texto en lineas de maximo 'maximo' caracteres sin cortar palabras.
std::vector<std::string> Aplicacion::dividirEnLineas(const std::string& texto, std::size_t maximo) {
    std::vector<std::string> lineas;
    std::istringstream flujo(texto);
    std::string palabra, linea;
    while (flujo >> palabra) {
        if (!linea.empty() && linea.size() + 1 + palabra.size() > maximo) {
            lineas.push_back(linea);
            linea.clear();
        }
        linea += (linea.empty() ? "" : " ") + palabra;
    }
    if (!linea.empty()) lineas.push_back(linea);
    return lineas;
}

// Dibuja el mensaje actual (rojo si es error, verde si es informativo).
void Aplicacion::dibujarMensaje(float x, float y, bool centrado) {
    if (mensaje.empty()) return;
    dibujarTexto(mensaje, x, y, 19, mensajeEsError ? COLOR_ERROR : COLOR_EXITO, centrado);
}

void Aplicacion::mostrarMensaje(const std::string& texto, bool esError) {
    mensaje = texto;
    mensajeEsError = esError;
}

Boton Aplicacion::crearBoton(float x, float y, float ancho, float alto, const std::string& etiqueta,
                             Accion accion, bool habilitado) {
    return Boton{sf::FloatRect(sf::Vector2f(x, y), sf::Vector2f(ancho, alto)), etiqueta, accion, habilitado};
}

// ----------------------------------------------------------------------
// Pantallas
// ----------------------------------------------------------------------

void Aplicacion::dibujarMenu() {
    dibujarTexto("8-PUZZLE", 450.f, 90.f, 68, COLOR_TITULO, true);
    dibujarTexto("Estructuras de Datos II - Algoritmo A*", 450.f, 150.f, 22, COLOR_TENUE, true);
}

void Aplicacion::dibujarAlias() {
    dibujarTexto("Modo manual", 450.f, 90.f, 40, COLOR_TITULO, true);
    dibujarTexto("Escribe tu alias (letras, números y _ ; máximo 12)", 450.f, 190.f, 22, COLOR_TEXTO, true);

    sf::RectangleShape caja(sf::Vector2f(400.f, 54.f));
    caja.setPosition({250.f, 235.f});
    caja.setFillColor(sf::Color(40, 46, 62));
    caja.setOutlineThickness(2.f);
    caja.setOutlineColor(sf::Color(110, 160, 235));
    ventana.draw(caja);

    dibujarTexto(alias + "|", 270.f, 247.f, 26, COLOR_TEXTO, false);
    dibujarMensaje(450.f, 320.f, true);
}

void Aplicacion::dibujarSeleccionNivel() {
    dibujarTexto("Elige el nivel", 450.f, 50.f, 38, COLOR_TITULO, true);
    dibujarTexto("Jugador: " + alias, 450.f, 90.f, 18, COLOR_TENUE, true);

    const Nivel* niveles[2] = {&nivelUno, &nivelDos};
    const float posicionesX[2] = {30.f, 470.f};

    for (int i = 0; i < 2; ++i) {
        sf::RectangleShape tarjeta(sf::Vector2f(400.f, 340.f));
        tarjeta.setPosition({posicionesX[i], 110.f});
        tarjeta.setFillColor(sf::Color(40, 46, 62));
        tarjeta.setOutlineThickness(2.f);
        tarjeta.setOutlineColor(sf::Color(90, 100, 130));
        ventana.draw(tarjeta);

        dibujarTexto(niveles[i]->obtenerNombre(), posicionesX[i] + 20.f, 125.f, 24, COLOR_TITULO, false);
        float y = 172.f;
        for (const std::string& regla : niveles[i]->obtenerReglas()) {
            bool primera = true;
            for (const std::string& linea : dividirEnLineas(regla, 42)) {
                dibujarTexto((primera ? "- " : "  ") + linea, posicionesX[i] + 20.f, y, 16, COLOR_TEXTO, false);
                primera = false;
                y += 22.f;
            }
            y += 8.f;
        }
    }
}

void Aplicacion::dibujarJuegoManual() {
    if (!modoManual) return;
    dibujarTexto("Modo manual - " + modoManual->obtenerNivel().obtenerNombre(), 40.f, 25.f, 28, COLOR_TITULO, false);

    dibujarTablero(modoManual->obtenerTablero(), MANUAL_X, MANUAL_Y, MANUAL_TAM,
                   modoManual->obtenerPosicionSugerida());

    // Panel de informacion
    dibujarTexto("Jugador: " + alias, 540.f, 120.f, 22, COLOR_TEXTO, false);

    std::string textoMovimientos = "Movimientos: " + std::to_string(modoManual->obtenerMovimientos());
    if (modoManual->obtenerLimiteMovimientos() > 0)
        textoMovimientos += " / " + std::to_string(modoManual->obtenerLimiteMovimientos());
    dibujarTexto(textoMovimientos, 540.f, 150.f, 22, COLOR_TEXTO, false);

    int restantes = modoManual->obtenerSugerenciasRestantes();
    std::string textoSugerencias = (restantes < 0)
        ? "Sugerencias usadas: " + std::to_string(modoManual->obtenerSugerenciasUsadas())
        : "Sugerencias restantes: " + std::to_string(restantes);
    dibujarTexto(textoSugerencias, 540.f, 180.f, 22, COLOR_TEXTO, false);

    if (modoManual->estaTerminado()) {
        dibujarTexto("Mínimo posible: " + std::to_string(modoManual->obtenerMovimientosOptimos()),
                     540.f, 208.f, 18, COLOR_TENUE, false);
    }

    dibujarTexto("Meta:", 540.f, 232.f, 18, COLOR_TENUE, false);
    dibujarTablero(modoManual->obtenerMeta(), MINI_X, MINI_Y, MINI_TAM);
    dibujarMensaje(40.f, 590.f, false);
}

void Aplicacion::dibujarConfigInteligente() {
    if (!modoInteligente) return;
    dibujarTexto("Modo inteligente", 450.f, 30.f, 32, COLOR_TITULO, true);
    dibujarTexto("Haz clic en una casilla y luego en otra para intercambiarlas.", 450.f, 70.f, 17,
                 COLOR_TENUE, true);
    dibujarMensaje(450.f, 100.f, true);

    dibujarTexto("Inicio", CONFIG_INICIO_X + CONFIG_TAM * 1.5f, 145.f, 22, COLOR_TEXTO, true);
    dibujarTexto("Meta", CONFIG_META_X + CONFIG_TAM * 1.5f, 145.f, 22, COLOR_TEXTO, true);

    dibujarTablero(modoInteligente->obtenerInicio(), CONFIG_INICIO_X, CONFIG_Y, CONFIG_TAM, -1,
                   tableroSeleccionado == 0 ? casillaSeleccionada : -1);
    dibujarTablero(modoInteligente->obtenerMeta(), CONFIG_META_X, CONFIG_Y, CONFIG_TAM, -1,
                   tableroSeleccionado == 1 ? casillaSeleccionada : -1);
}

void Aplicacion::dibujarSolucion() {
    if (!modoInteligente) return;
    dibujarTexto("Solución paso a paso (A*)", 40.f, 25.f, 28, COLOR_TITULO, false);

    dibujarTablero(modoInteligente->obtenerTableroDelPaso(), SOLUCION_X, SOLUCION_Y, SOLUCION_TAM,
                   modoInteligente->obtenerPosicionPiezaMovida());

    dibujarTexto("Paso " + std::to_string(modoInteligente->obtenerPasoActual()) + " de " +
                 std::to_string(modoInteligente->obtenerTotalPasos()), 540.f, 120.f, 26, COLOR_TEXTO, false);
    dibujarTexto("Solución óptima: " + std::to_string(modoInteligente->obtenerTotalPasos()) + " movimientos",
                 540.f, 160.f, 18, COLOR_TENUE, false);
    if (modoInteligente->estaTerminado()) {
        dibujarTexto("¡Meta alcanzada!", 540.f, 192.f, 20, COLOR_EXITO, false);
    }
    dibujarTexto("Meta:", 540.f, 232.f, 18, COLOR_TENUE, false);
    dibujarTablero(modoInteligente->obtenerMeta(), MINI_X, MINI_Y, MINI_TAM);
}

void Aplicacion::dibujarReporte() {
    dibujarTexto("Reporte de puntuaciones", 450.f, 45.f, 36, COLOR_TITULO, true);
    std::vector<Jugador> reporte = puntuaciones.obtenerReporteOrdenado();

    if (reporte.empty()) {
        dibujarTexto("Aún no hay puntuaciones registradas.", 450.f, 260.f, 22, COLOR_TENUE, true);
        return;
    }
    dibujarTexto("#", 140.f, 100.f, 22, COLOR_TITULO, false);
    dibujarTexto("Alias", 200.f, 100.f, 22, COLOR_TITULO, false);
    dibujarTexto("Puntos", 430.f, 100.f, 22, COLOR_TITULO, false);
    dibujarTexto("Última partida", 560.f, 100.f, 22, COLOR_TITULO, false);

    for (std::size_t i = 0; i < reporte.size() && i < 10; ++i) {
        float y = 145.f + static_cast<float>(i) * 38.f;
        dibujarTexto(std::to_string(i + 1), 140.f, y, 20, COLOR_TEXTO, false);
        dibujarTexto(reporte[i].obtenerAlias(), 200.f, y, 20, COLOR_TEXTO, false);
        dibujarTexto(std::to_string(reporte[i].obtenerPuntos()), 430.f, y, 20, COLOR_TEXTO, false);
        dibujarTexto(reporte[i].obtenerFecha(), 560.f, y, 20, COLOR_TENUE, false);
    }
}

// ----------------------------------------------------------------------
// Botones de cada pantalla
// ----------------------------------------------------------------------

std::vector<Boton> Aplicacion::obtenerBotones() const {
    std::vector<Boton> botones;
    switch (pantalla) {
    case Pantalla::MenuPrincipal:
        botones.push_back(crearBoton(300.f, 200.f, 300.f, 56.f, "Modo manual", Accion::IrManual));
        botones.push_back(crearBoton(300.f, 275.f, 300.f, 56.f, "Modo inteligente", Accion::IrInteligente));
        botones.push_back(crearBoton(300.f, 350.f, 300.f, 56.f, "Reporte de puntuaciones", Accion::IrReporte));
        botones.push_back(crearBoton(300.f, 425.f, 300.f, 56.f, "Salir", Accion::Salir));
        break;
    case Pantalla::PedirAlias:
        botones.push_back(crearBoton(300.f, 380.f, 300.f, 50.f, "Continuar", Accion::ConfirmarAlias));
        botones.push_back(crearBoton(300.f, 445.f, 300.f, 44.f, "Volver", Accion::VolverMenu));
        break;
    case Pantalla::SeleccionNivel:
        botones.push_back(crearBoton(60.f, 470.f, 340.f, 50.f, "Jugar Nivel 1", Accion::ElegirNivelUno));
        botones.push_back(crearBoton(500.f, 470.f, 340.f, 50.f, "Jugar Nivel 2", Accion::ElegirNivelDos));
        botones.push_back(crearBoton(300.f, 560.f, 300.f, 44.f, "Volver", Accion::VolverMenu));
        break;
    case Pantalla::JuegoManual: {
        bool puedeSugerir = modoManual && !modoManual->estaTerminado();
        botones.push_back(crearBoton(540.f, 420.f, 320.f, 44.f, "Nuevo juego aleatorio", Accion::NuevoJuego));
        botones.push_back(crearBoton(540.f, 475.f, 320.f, 44.f, "Sugerir movimiento", Accion::Sugerir, puedeSugerir));
        botones.push_back(crearBoton(540.f, 530.f, 320.f, 44.f, "Menú principal", Accion::VolverMenu));
        break;
    }
    case Pantalla::ConfigInteligente:
        botones.push_back(crearBoton(60.f, 460.f, 270.f, 44.f, "Inicio aleatorio", Accion::InicioAleatorio));
        botones.push_back(crearBoton(570.f, 460.f, 270.f, 44.f, "Meta clásica", Accion::MetaClasica));
        botones.push_back(crearBoton(300.f, 515.f, 300.f, 50.f, "Resolver con A*", Accion::Resolver));
        botones.push_back(crearBoton(300.f, 575.f, 300.f, 44.f, "Menú principal", Accion::VolverMenu));
        break;
    case Pantalla::SolucionInteligente:
        botones.push_back(crearBoton(540.f, 420.f, 155.f, 44.f, "< Anterior", Accion::PasoAnterior));
        botones.push_back(crearBoton(705.f, 420.f, 155.f, 44.f, "Siguiente >", Accion::PasoSiguiente));
        botones.push_back(crearBoton(540.f, 475.f, 320.f, 44.f,
                                     reproduccionAutomatica ? "Pausar" : "Reproducir automático",
                                     Accion::Reproducir));
        botones.push_back(crearBoton(540.f, 530.f, 320.f, 44.f, "Volver a configurar", Accion::VolverConfig));
        break;
    case Pantalla::Reporte:
        botones.push_back(crearBoton(300.f, 570.f, 300.f, 44.f, "Volver", Accion::VolverMenu));
        break;
    }
    return botones;
}

// ----------------------------------------------------------------------
// Acciones y eventos
// ----------------------------------------------------------------------

void Aplicacion::ejecutarAccion(Accion accion) {
    switch (accion) {
    case Accion::IrManual:
        mostrarMensaje("", false);
        pantalla = Pantalla::PedirAlias;
        break;
    case Accion::IrInteligente:
        modoInteligente = std::make_unique<ModoInteligente>();
        modoInteligente->iniciar();
        tableroSeleccionado = -1;
        casillaSeleccionada = -1;
        mostrarMensaje("", false);
        pantalla = Pantalla::ConfigInteligente;
        break;
    case Accion::IrReporte:
        puntuaciones.cargar();
        pantalla = Pantalla::Reporte;
        break;
    case Accion::Salir:
        ventana.close();
        break;
    case Accion::ConfirmarAlias:
        if (alias.empty()) {
            mostrarMensaje("El alias no puede estar vacío.", true);
        } else {
            mostrarMensaje("", false);
            pantalla = Pantalla::SeleccionNivel;
        }
        break;
    case Accion::ElegirNivelUno:
        modoManual = std::make_unique<ModoManual>(std::make_unique<NivelUno>());
        modoManual->iniciar();
        puntosRegistrados = false;
        mostrarMensaje("", false);
        pantalla = Pantalla::JuegoManual;
        break;
    case Accion::ElegirNivelDos:
        modoManual = std::make_unique<ModoManual>(std::make_unique<NivelDos>());
        modoManual->iniciar();
        puntosRegistrados = false;
        mostrarMensaje("", false);
        pantalla = Pantalla::JuegoManual;
        break;
    case Accion::VolverMenu:
        reproduccionAutomatica = false;
        mostrarMensaje("", false);
        pantalla = Pantalla::MenuPrincipal;
        break;
    case Accion::NuevoJuego:
        if (modoManual) {
            modoManual->iniciar();
            puntosRegistrados = false;
            mostrarMensaje("", false);
        }
        break;
    case Accion::Sugerir:
        if (modoManual) {
            if (modoManual->pedirSugerencia()) {
                mostrarMensaje("Mueve la pieza resaltada en amarillo.", false);
            } else {
                sonidos.reproducirError();
                mostrarMensaje("No quedan sugerencias disponibles.", true);
            }
        }
        break;
    case Accion::InicioAleatorio:
        if (modoInteligente) {
            modoInteligente->generarInicioAleatorio();
            tableroSeleccionado = -1;
            mostrarMensaje("", false);
        }
        break;
    case Accion::MetaClasica:
        if (modoInteligente) {
            modoInteligente->restablecerMetaClasica();
            tableroSeleccionado = -1;
            mostrarMensaje("", false);
        }
        break;
    case Accion::Resolver:
        if (modoInteligente) {
            if (modoInteligente->calcularSolucion()) {
                reproduccionAutomatica = false;
                mostrarMensaje("", false);
                pantalla = Pantalla::SolucionInteligente;
            } else {
                sonidos.reproducirError();
                mostrarMensaje(modoInteligente->obtenerMotivoError(), true);
            }
        }
        break;
    case Accion::VolverConfig:
        reproduccionAutomatica = false;
        pantalla = Pantalla::ConfigInteligente;
        break;
    case Accion::PasoAnterior:
        if (modoInteligente && modoInteligente->retrocederPaso()) sonidos.reproducirMovimiento();
        break;
    case Accion::PasoSiguiente:
        if (modoInteligente && modoInteligente->avanzarPaso()) sonidos.reproducirMovimiento();
        break;
    case Accion::Reproducir:
        reproduccionAutomatica = !reproduccionAutomatica;
        relojReproduccion.restart();
        break;
    }
}

// Convierte un punto de la ventana en la posicion de casilla (0..8) o -1 si queda fuera.
int Aplicacion::calcularCasilla(sf::Vector2f punto, float x, float y, float tamCasilla) const {
    float relativoX = punto.x - x;
    float relativoY = punto.y - y;
    float lado = tamCasilla * Tablero::LADO;
    if (relativoX < 0.f || relativoY < 0.f || relativoX >= lado || relativoY >= lado) return -1;
    return static_cast<int>(relativoY / tamCasilla) * Tablero::LADO + static_cast<int>(relativoX / tamCasilla);
}

// Gana o pierde: registra puntos una sola vez en el archivo.
void Aplicacion::revisarFinDePartida() {
    if (!modoManual) return;
    if (modoManual->haGanado() && !puntosRegistrados) {
        int puntos = modoManual->calcularPuntosObtenidos();
        puntuaciones.cargar();                          // toma lo ultimo guardado en el archivo
        puntuaciones.registrarPuntos(alias, puntos);
        bool guardado = puntuaciones.guardar();
        puntosRegistrados = true;
        sonidos.reproducirVictoria();
        std::string texto = "¡Ganaste en " + std::to_string(modoManual->obtenerMovimientos()) +
                            " movimientos! +" + std::to_string(puntos) + " puntos.";
        if (!guardado) texto += " (No se pudo guardar el archivo)";
        mostrarMensaje(texto, !guardado);
    } else if (modoManual->haPerdido()) {
        sonidos.reproducirError();
        mostrarMensaje("Alcanzaste el límite de movimientos. Partida perdida (0 puntos).", true);
    }
}

void Aplicacion::clicEnJuegoManual(sf::Vector2f posicion) {
    if (!modoManual || modoManual->estaTerminado()) return;
    int casilla = calcularCasilla(posicion, MANUAL_X, MANUAL_Y, MANUAL_TAM);
    if (casilla < 0) return;

    if (modoManual->procesarClic(casilla)) {
        sonidos.reproducirMovimiento();
        mostrarMensaje("", false);
        revisarFinDePartida();
    } else {
        sonidos.reproducirError();      // ficha que no esta junto al hueco
    }
}

// Edicion de inicio/meta: primer clic selecciona, segundo clic intercambia.
void Aplicacion::clicEnConfiguracion(sf::Vector2f posicion) {
    if (!modoInteligente) return;
    int tablero = -1;
    int casilla = calcularCasilla(posicion, CONFIG_INICIO_X, CONFIG_Y, CONFIG_TAM);
    if (casilla >= 0) {
        tablero = 0;
    } else {
        casilla = calcularCasilla(posicion, CONFIG_META_X, CONFIG_Y, CONFIG_TAM);
        if (casilla >= 0) tablero = 1;
    }
    if (tablero < 0) return;

    if (tableroSeleccionado != tablero) {               // primera seleccion (o cambio de tablero)
        tableroSeleccionado = tablero;
        casillaSeleccionada = casilla;
    } else if (casillaSeleccionada == casilla) {        // clic repetido: quita la seleccion
        tableroSeleccionado = -1;
    } else {                                            // segunda casilla: intercambia
        if (tablero == 0) modoInteligente->intercambiarCasillasInicio(casillaSeleccionada, casilla);
        else modoInteligente->intercambiarCasillasMeta(casillaSeleccionada, casilla);
        tableroSeleccionado = -1;
        sonidos.reproducirMovimiento();
        mostrarMensaje("", false);
    }
}

void Aplicacion::manejarClic(sf::Vector2f posicion) {
    for (const Boton& boton : obtenerBotones()) {
        if (boton.habilitado && boton.area.contains(posicion)) {
            ejecutarAccion(boton.accion);
            return;
        }
    }
    if (pantalla == Pantalla::JuegoManual) {
        clicEnJuegoManual(posicion);
    } else if (pantalla == Pantalla::ConfigInteligente) {
        clicEnConfiguracion(posicion);
    } else if (pantalla == Pantalla::SolucionInteligente && modoInteligente) {
        if (calcularCasilla(posicion, SOLUCION_X, SOLUCION_Y, SOLUCION_TAM) >= 0 &&
            modoInteligente->procesarClic(0)) {
            sonidos.reproducirMovimiento();     // clic sobre el tablero = siguiente paso
        }
    }
}

// Solo se aceptan letras, numeros y guion bajo en el alias.
void Aplicacion::manejarTexto(char32_t unicode) {
    if (pantalla != Pantalla::PedirAlias) return;
    if (unicode < 128 && (std::isalnum(static_cast<int>(unicode)) || unicode == U'_') &&
        alias.size() < MAX_ALIAS) {
        alias.push_back(static_cast<char>(unicode));
        mostrarMensaje("", false);
    }
}

void Aplicacion::manejarTecla(sf::Keyboard::Key tecla) {
    if (tecla == sf::Keyboard::Key::Escape && pantalla != Pantalla::MenuPrincipal) {
        ejecutarAccion(Accion::VolverMenu);
    } else if (tecla == sf::Keyboard::Key::Enter && pantalla == Pantalla::PedirAlias) {
        ejecutarAccion(Accion::ConfirmarAlias);
    } else if (tecla == sf::Keyboard::Key::Backspace && pantalla == Pantalla::PedirAlias && !alias.empty()) {
        alias.pop_back();
    }
}

void Aplicacion::manejarEvento(const sf::Event& evento) {
    if (evento.is<sf::Event::Closed>()) {
        ventana.close();
    } else if (const auto* clic = evento.getIf<sf::Event::MouseButtonPressed>()) {
        if (clic->button == sf::Mouse::Button::Left) manejarClic(sf::Vector2f(clic->position));
    } else if (const auto* texto = evento.getIf<sf::Event::TextEntered>()) {
        manejarTexto(texto->unicode);
    } else if (const auto* tecla = evento.getIf<sf::Event::KeyPressed>()) {
        manejarTecla(tecla->code);
    }
}

// ----------------------------------------------------------------------
// Ciclo principal
// ----------------------------------------------------------------------

// Reproduccion automatica de la solucion: un paso cada 0.6 segundos.
void Aplicacion::actualizar() {
    if (pantalla == Pantalla::SolucionInteligente && reproduccionAutomatica && modoInteligente &&
        relojReproduccion.getElapsedTime().asSeconds() > 0.6f) {
        relojReproduccion.restart();
        if (modoInteligente->avanzarPaso()) sonidos.reproducirMovimiento();
        else reproduccionAutomatica = false;
    }
}

void Aplicacion::dibujar() {
    ventana.clear(COLOR_FONDO);
    switch (pantalla) {
    case Pantalla::MenuPrincipal: dibujarMenu(); break;
    case Pantalla::PedirAlias: dibujarAlias(); break;
    case Pantalla::SeleccionNivel: dibujarSeleccionNivel(); break;
    case Pantalla::JuegoManual: dibujarJuegoManual(); break;
    case Pantalla::ConfigInteligente: dibujarConfigInteligente(); break;
    case Pantalla::SolucionInteligente: dibujarSolucion(); break;
    case Pantalla::Reporte: dibujarReporte(); break;
    }
    for (const Boton& boton : obtenerBotones()) dibujarBoton(boton);
    ventana.display();
}

void Aplicacion::ejecutar() {
    while (ventana.isOpen()) {
        while (const std::optional<sf::Event> evento = ventana.pollEvent()) {
            manejarEvento(*evento);
        }
        actualizar();
        dibujar();
    }
}
