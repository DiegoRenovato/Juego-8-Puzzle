// Aplicacion.cpp
// Tema "Invierno": azul noche, pizarra y cielo con acento ambar.
#include "Aplicacion.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <optional>
#include <sstream>

namespace {
    // ---- Medidas (constantes, no variables globales) ----
    constexpr unsigned int ANCHO_VENTANA = 900;
    constexpr unsigned int ALTO_VENTANA = 640;
    constexpr float PI = 3.14159265358979f;
    constexpr std::size_t MAX_ALIAS = 12;

    constexpr float TABLERO_X = 28.f, TABLERO_Y = 104.f, TABLERO_LADO = 440.f;   // tablero grande
    constexpr float TABLERO_MARGEN = 14.f, TABLERO_SEPARACION = 8.f;
    constexpr float COL_X = 500.f, COL_ANCHO = 372.f;                            // columna derecha
    constexpr float CONFIG_LADO = 300.f, CONFIG_Y = 148.f;                       // tableros de configuracion
    constexpr float CONFIG_INICIO_X = 70.f, CONFIG_META_X = 530.f;

    // ---- Paleta Invierno ----
    const sf::Color FONDO(29, 45, 68);          // azul noche
    const sf::Color PIZARRA(62, 92, 118);
    const sf::Color LAVANDA(138, 169, 196);
    const sf::Color CIELO(201, 220, 232);
    const sf::Color PORCELANA(234, 242, 248);
    const sf::Color HUECO(22, 35, 55);
    const sf::Color AMBAR(244, 201, 93);
    const sf::Color TINTA(29, 45, 68);
    const sf::Color ROJO_SUAVE(240, 140, 140);
    const sf::Color VERDE_SUAVE(140, 222, 160);

    // Color de la ficha segun la fila donde debe quedar en la meta
    sf::Color colorDeFicha(int valor) {
        if (valor <= 3) return PORCELANA;
        if (valor <= 6) return CIELO;
        return LAVANDA;
    }

    /**
     * Rectangulo con esquinas redondeadas (SFML no trae uno).
     * Los puntos se generan en sentido horario empezando por la esquina superior derecha.
     */
    class RectanguloRedondeado : public sf::Shape {
    private:
        sf::Vector2f tamanio;
        float radio;
        static constexpr std::size_t PUNTOS_POR_ESQUINA = 12;

    public:
        RectanguloRedondeado(sf::Vector2f tamanio, float radio) : tamanio(tamanio), radio(radio) {
            update();
        }

        std::size_t getPointCount() const override { return PUNTOS_POR_ESQUINA * 4; }

        sf::Vector2f getPoint(std::size_t indice) const override {
            float r = std::min(radio, std::min(tamanio.x, tamanio.y) / 2.f);
            std::size_t esquina = indice / PUNTOS_POR_ESQUINA;
            std::size_t paso = indice % PUNTOS_POR_ESQUINA;
            float centros[4][2] = {{tamanio.x - r, r}, {tamanio.x - r, tamanio.y - r},
                                   {r, tamanio.y - r}, {r, r}};
            float grados = -90.f + 90.f * static_cast<float>(esquina) +
                           90.f * static_cast<float>(paso) / static_cast<float>(PUNTOS_POR_ESQUINA - 1);
            float radianes = grados * PI / 180.f;
            return {centros[esquina][0] + r * std::cos(radianes),
                    centros[esquina][1] + r * std::sin(radianes)};
        }
    };
}

// ----------------------------------------------------------------------
// Construccion e inicializacion
// ----------------------------------------------------------------------

// Suavizado de bordes para que los circulos se vean limpios.
sf::ContextSettings Aplicacion::crearAjustesGraficos() {
    sf::ContextSettings ajustes;
    ajustes.antiAliasingLevel = 4;
    return ajustes;
}

Aplicacion::Aplicacion()
    : ventana(sf::VideoMode({ANCHO_VENTANA, ALTO_VENTANA}), "8-Puzzle",
              sf::Style::Titlebar | sf::Style::Close | sf::Style::Resize, sf::State::Windowed, crearAjustesGraficos()),
      fuenteCargada(false), fuenteNegritaCargada(false), puntuaciones("puntuaciones.txt"),
      pantalla(Pantalla::MenuPrincipal), mensajeEsError(false),
      tableroSeleccionado(-1), casillaSeleccionada(-1),
      reproduccionAutomatica(false), puntosRegistrados(false) {
    ventana.setFramerateLimit(60);
}

// Busca primero la fuente Sora en assets/ y luego fuentes comunes del sistema.
bool Aplicacion::cargarFuentes() {
    const std::vector<std::string> carpetas = {"assets/", "../assets/", "../../assets/"};
    const std::vector<std::string> normales = {"Sora-Regular.ttf", "Sora-Medium.ttf", "fuente.ttf"};
    const std::vector<std::string> negritas = {"Sora-Bold.ttf", "Sora-SemiBold.ttf", "Sora-ExtraBold.ttf"};

    for (const std::string& carpeta : carpetas) {
        for (const std::string& nombre : normales) {
            if (!fuenteCargada && fuente.openFromFile(carpeta + nombre)) fuenteCargada = true;
        }
        for (const std::string& nombre : negritas) {
            if (!fuenteNegritaCargada && fuenteNegrita.openFromFile(carpeta + nombre)) fuenteNegritaCargada = true;
        }
    }
    if (!fuenteCargada) {
        const std::vector<std::string> sistema = {
            "C:/Windows/Fonts/segoeui.ttf", "C:/Windows/Fonts/arial.ttf",
            "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", "/usr/share/fonts/TTF/DejaVuSans.ttf",
            "/System/Library/Fonts/Supplemental/Arial.ttf"};
        for (const std::string& ruta : sistema) {
            if (fuente.openFromFile(ruta)) { fuenteCargada = true; break; }
        }
    }
    if (!fuenteNegritaCargada) {
        const std::vector<std::string> sistemaNegrita = {
            "C:/Windows/Fonts/segoeuib.ttf", "C:/Windows/Fonts/arialbd.ttf",
            "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf"};
        for (const std::string& ruta : sistemaNegrita) {
            if (fuenteNegrita.openFromFile(ruta)) { fuenteNegritaCargada = true; break; }
        }
    }
    return fuenteCargada;
}

bool Aplicacion::inicializar() {
    cargarFuentes();
    puntuaciones.cargar();      // si el archivo aun no existe no pasa nada
    return fuenteCargada;
}

// ----------------------------------------------------------------------
// Utilidades de dibujo
// ----------------------------------------------------------------------

// Texto UTF-8 posicionado por su centro vertical. 'x' es el borde izquierdo, el centro
// o el borde derecho segun la alineacion.
void Aplicacion::dibujarTexto(const std::string& contenido, float x, float yCentro, unsigned int tamanio,
                              sf::Color color, Alineacion alineacion, bool negrita, float espaciado) {
    const sf::Font& tipo = (negrita && fuenteNegritaCargada) ? fuenteNegrita : fuente;
    sf::Text texto(tipo, sf::String::fromUtf8(contenido.begin(), contenido.end()), tamanio);
    texto.setFillColor(color);
    if (negrita && !fuenteNegritaCargada) texto.setStyle(sf::Text::Bold);
    texto.setLetterSpacing(espaciado);

    sf::FloatRect caja = texto.getLocalBounds();
    float origenX = caja.position.x;
    if (alineacion == Alineacion::Centro) origenX += caja.size.x / 2.f;
    else if (alineacion == Alineacion::Derecha) origenX += caja.size.x;
    texto.setOrigin({origenX, caja.position.y + caja.size.y / 2.f});
    texto.setPosition({x, yCentro});
    ventana.draw(texto);
}

// Ancho en pixeles que ocupa un texto.
float Aplicacion::medirAncho(const std::string& contenido, unsigned int tamanio, bool negrita) {
    const sf::Font& tipo = (negrita && fuenteNegritaCargada) ? fuenteNegrita : fuente;
    sf::Text texto(tipo, sf::String::fromUtf8(contenido.begin(), contenido.end()), tamanio);
    if (negrita && !fuenteNegritaCargada) texto.setStyle(sf::Text::Bold);
    return texto.getLocalBounds().size.x;
}

void Aplicacion::dibujarRectRedondeado(sf::FloatRect area, float radio, sf::Color relleno,
                                       sf::Color borde, float grosor) {
    RectanguloRedondeado forma(area.size, radio);
    forma.setPosition(area.position);
    forma.setFillColor(relleno);
    forma.setOutlineColor(borde);
    forma.setOutlineThickness(grosor);
    ventana.draw(forma);
}

void Aplicacion::dibujarCirculo(float cx, float cy, float radio, sf::Color relleno) {
    sf::CircleShape circulo(radio, 72);
    circulo.setOrigin({radio, radio});
    circulo.setPosition({cx, cy});
    circulo.setFillColor(relleno);
    ventana.draw(circulo);
}

// Flecha ambar hacia la derecha (se dibuja con formas para no depender de la fuente).
void Aplicacion::dibujarFlecha(float cx, float cy) {
    sf::RectangleShape cuerpo(sf::Vector2f(26.f, 6.f));
    cuerpo.setOrigin({13.f, 3.f});
    cuerpo.setPosition({cx - 6.f, cy});
    cuerpo.setFillColor(AMBAR);
    ventana.draw(cuerpo);

    sf::CircleShape punta(12.f, 3);                 // triangulo
    punta.setOrigin({12.f, 12.f});
    punta.setRotation(sf::degrees(90.f));
    punta.setPosition({cx + 12.f, cy});
    punta.setFillColor(AMBAR);
    ventana.draw(punta);
}

// Boton con tres estilos y efecto al pasar el mouse.
void Aplicacion::dibujarBoton(const Boton& boton) {
    sf::Vector2f raton = ventana.mapPixelToCoords(sf::Mouse::getPosition(ventana));
    bool encima = boton.habilitado && boton.area.contains(raton);

    sf::Color relleno, borde, colorTexto;
    switch (boton.estilo) {
    case EstiloBoton::Primario:
        relleno = encima ? PORCELANA : CIELO; borde = relleno; colorTexto = TINTA; break;
    case EstiloBoton::Secundario:
        relleno = encima ? sf::Color(62, 92, 118, 150) : sf::Color::Transparent;
        borde = encima ? CIELO : LAVANDA; colorTexto = PORCELANA; break;
    default:    // Chip
        relleno = encima ? sf::Color(84, 116, 142) : PIZARRA; borde = relleno; colorTexto = PORCELANA; break;
    }
    if (!boton.habilitado) {
        relleno = (boton.estilo == EstiloBoton::Secundario) ? sf::Color::Transparent : PIZARRA;
        borde = PIZARRA; colorTexto = sf::Color(110, 135, 160);
    }

    const float grosor = 2.f;       // el borde se dibuja hacia afuera: se reduce el area
    sf::FloatRect interior(boton.area.position + sf::Vector2f(grosor, grosor),
                           boton.area.size - sf::Vector2f(2.f * grosor, 2.f * grosor));
    float radio = (boton.estilo == EstiloBoton::Chip) ? interior.size.y / 2.f : 14.f;
    dibujarRectRedondeado(interior, radio, relleno, borde, grosor);

    unsigned int tamanio = (boton.estilo == EstiloBoton::Chip) ? 14 : 15;
    dibujarTexto(boton.etiqueta, boton.area.position.x + boton.area.size.x / 2.f,
                 boton.area.position.y + boton.area.size.y / 2.f, tamanio, colorTexto,
                 Alineacion::Centro, true);
}

// Tablero de fichas circulares. Si conMarco es true se dibuja el marco redondeado y las sombras.
// 'resaltada' y 'seleccionada' llevan un anillo ambar.
void Aplicacion::dibujarTablero(const Tablero& tablero, float x, float y, float lado, bool conMarco,
                                float margenInterno, float separacion, int resaltada, int seleccionada) {
    if (conMarco) dibujarRectRedondeado(sf::FloatRect({x, y}, {lado, lado}), lado * 0.085f, PIZARRA);

    float celda = (lado - 2.f * margenInterno - 2.f * separacion) / Tablero::LADO;
    float radio = celda / 2.f;

    for (int posicion = 0; posicion < Tablero::TOTAL; ++posicion) {
        float cx = x + margenInterno + static_cast<float>(posicion % Tablero::LADO) * (celda + separacion) + radio;
        float cy = y + margenInterno + static_cast<float>(posicion / Tablero::LADO) * (celda + separacion) + radio;
        int valor = tablero.obtenerValor(posicion);

        if (valor == 0) {                               // espacio libre
            dibujarCirculo(cx, cy, radio, HUECO);
            continue;
        }
        if (conMarco) {                                 // sombra suave bajo la ficha
            for (int capa = 0; capa < 3; ++capa)
                dibujarCirculo(cx, cy + 5.f, radio + 1.5f * static_cast<float>(capa), sf::Color(0, 0, 0, 26));
        }
        if (posicion == resaltada || posicion == seleccionada) {
            dibujarCirculo(cx, cy, radio + 7.f, AMBAR);
            dibujarCirculo(cx, cy, radio + 3.f, PIZARRA);
        }
        dibujarCirculo(cx, cy, radio, colorDeFicha(valor));
        dibujarTexto(std::to_string(valor), cx, cy, static_cast<unsigned int>(celda * 0.41f), TINTA,
                     Alineacion::Centro, true);
    }
}

// Logo circular con el 8, titulo y subtitulo (parte superior de las pantallas).
void Aplicacion::dibujarEncabezado(const std::string& titulo, const std::string& subtitulo) {
    dibujarCirculo(54.f, 56.f, 26.f, CIELO);
    dibujarTexto("8", 54.f, 56.f, 30, TINTA, Alineacion::Centro, true);
    dibujarTexto(titulo, 94.f, 44.f, 28, PORCELANA, Alineacion::Izquierda, true);
    dibujarTexto(subtitulo, 94.f, 72.f, 13, LAVANDA);
}

// Etiqueta redondeada alineada a la derecha del encabezado (alias del jugador).
void Aplicacion::dibujarChip(const std::string& texto) {
    float ancho = medirAncho(texto, 14, true) + 36.f;
    dibujarRectRedondeado(sf::FloatRect({872.f - ancho, 39.f}, {ancho, 34.f}), 17.f, PIZARRA);
    dibujarTexto(texto, 872.f - ancho / 2.f, 56.f, 14, PORCELANA, Alineacion::Centro, true);
}

// Linea inferior con punto de color: pista, aviso de error o resultado.
void Aplicacion::dibujarBarraMensaje(float yCentro, bool centrada, const std::string& textoPorDefecto) {
    std::string texto = mensaje.empty() ? textoPorDefecto : mensaje;
    sf::Color colorPunto = mensaje.empty() ? AMBAR : (mensajeEsError ? ROJO_SUAVE : VERDE_SUAVE);
    sf::Color colorTexto = mensaje.empty() ? LAVANDA : PORCELANA;

    if (centrada) {
        dibujarTexto(texto, 450.f, yCentro, 15, mensaje.empty() ? LAVANDA : colorPunto, Alineacion::Centro);
    } else {
        dibujarCirculo(35.f, yCentro, 9.f, PORCELANA);
        dibujarCirculo(35.f, yCentro, 7.f, colorPunto);
        dibujarTexto(texto, 56.f, yCentro, 15, colorTexto);
    }
}

// Tarjeta pequeña de dato: etiqueta en mayusculas y valor grande.
void Aplicacion::dibujarTarjetaDato(float x, float y, float ancho, const std::string& etiqueta,
                                    const std::string& valor) {
    dibujarRectRedondeado(sf::FloatRect({x, y}, {ancho, 82.f}), 22.f, PIZARRA);
    dibujarTexto(etiqueta, x + 14.f, y + 24.f, 10, CIELO, Alineacion::Izquierda, false, 1.15f);
    dibujarTexto(valor, x + 14.f, y + 56.f, valor.size() > 5 ? 20 : 28, PORCELANA, Alineacion::Izquierda, true);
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

void Aplicacion::mostrarMensaje(const std::string& texto, bool esError) {
    mensaje = texto;
    mensajeEsError = esError;
}

Boton Aplicacion::crearBoton(float x, float y, float ancho, float alto, const std::string& etiqueta,
                             Accion accion, EstiloBoton estilo, bool habilitado) {
    return Boton{sf::FloatRect(sf::Vector2f(x, y), sf::Vector2f(ancho, alto)), etiqueta, accion, habilitado, estilo};
}

// ----------------------------------------------------------------------
// Pantallas
// ----------------------------------------------------------------------

// Logo grande con anillo y punto ambar (guiño al espacio libre) + titulo espaciado.
void Aplicacion::dibujarMenu() {
    dibujarCirculo(450.f, 130.f, 63.f, LAVANDA);
    dibujarCirculo(450.f, 130.f, 62.f, PIZARRA);
    dibujarCirculo(450.f, 130.f, 52.f, CIELO);
    dibujarTexto("8", 450.f, 130.f, 64, TINTA, Alineacion::Centro, true);
    dibujarCirculo(493.f, 173.f, 15.f, FONDO);
    dibujarCirculo(493.f, 173.f, 11.f, AMBAR);
    dibujarTexto("PUZZLE", 450.f, 232.f, 40, PORCELANA, Alineacion::Centro, true, 1.55f);
}

void Aplicacion::dibujarAlias() {
    dibujarTexto("Modo manual", 450.f, 110.f, 36, PORCELANA, Alineacion::Centro, true);
    dibujarTexto("Escribe tu alias (letras, números y _ ; máximo 12)", 450.f, 180.f, 18, LAVANDA,
                 Alineacion::Centro);
    dibujarRectRedondeado(sf::FloatRect({252.f, 212.f}, {396.f, 50.f}), 16.f, PIZARRA, CIELO, 2.f);
    dibujarTexto(alias + "|", 274.f, 237.f, 24, PORCELANA, Alineacion::Izquierda, true);
    if (!mensaje.empty()) dibujarTexto(mensaje, 450.f, 298.f, 16, ROJO_SUAVE, Alineacion::Centro);
}

void Aplicacion::dibujarSeleccionNivel() {
    dibujarTexto("Elige el nivel", 450.f, 56.f, 36, PORCELANA, Alineacion::Centro, true);
    dibujarTexto("Jugador: " + alias, 450.f, 92.f, 14, LAVANDA, Alineacion::Centro);

    const Nivel* niveles[2] = {&nivelUno, &nivelDos};
    const float posicionesX[2] = {28.f, 458.f};
    const float anchoTarjeta = 414.f;

    for (int i = 0; i < 2; ++i) {
        float x = posicionesX[i];
        dibujarRectRedondeado(sf::FloatRect({x, 120.f}, {anchoTarjeta, 410.f}), 22.f, PIZARRA);
        dibujarTexto(niveles[i]->obtenerNombre(), x + 22.f, 152.f, 22, PORCELANA, Alineacion::Izquierda, true);

        float y = 196.f;
        for (const std::string& regla : niveles[i]->obtenerReglas()) {
            std::vector<std::string> lineas = dividirEnLineas(regla, 44);
            float altoRegla = static_cast<float>(lineas.size()) * 21.f;
            dibujarRectRedondeado(sf::FloatRect({x + 22.f, y - 10.f}, {3.f, altoRegla}), 1.5f, LAVANDA);
            for (const std::string& linea : lineas) {
                dibujarTexto(linea, x + 36.f, y, 14, PORCELANA);
                y += 21.f;
            }
            y += 12.f;
        }
    }
}

void Aplicacion::dibujarJuegoManual() {
    if (!modoManual) return;
    dibujarEncabezado("8-Puzzle", modoManual->obtenerNivel().obtenerNombre());
    dibujarChip(alias);

    dibujarTablero(modoManual->obtenerTablero(), TABLERO_X, TABLERO_Y, TABLERO_LADO, true,
                   TABLERO_MARGEN, TABLERO_SEPARACION, modoManual->obtenerPosicionSugerida());

    // Tres tarjetas: movimientos, sugerencias y puntos
    std::string movimientos = std::to_string(modoManual->obtenerMovimientos());
    if (modoManual->obtenerLimiteMovimientos() > 0)
        movimientos += " / " + std::to_string(modoManual->obtenerLimiteMovimientos());

    int restantes = modoManual->obtenerSugerenciasRestantes();
    std::string sugerencias = (restantes < 0)
        ? std::to_string(modoManual->obtenerSugerenciasUsadas())
        : std::to_string(restantes) + " / " + std::to_string(modoManual->obtenerNivel().obtenerLimiteSugerencias());

    dibujarTarjetaDato(COL_X, 104.f, 117.f, "MOVIMIENTOS", movimientos);
    dibujarTarjetaDato(COL_X + 127.f, 104.f, 117.f, "SUGERENCIAS", sugerencias);
    dibujarTarjetaDato(COL_X + 254.f, 104.f, 118.f, "PUNTOS", std::to_string(modoManual->calcularPuntosActuales()));

    // Tarjeta de la meta: mini tablero + indicacion
    dibujarRectRedondeado(sf::FloatRect({COL_X, 204.f}, {COL_ANCHO, 164.f}), 22.f, PIZARRA);
    dibujarTablero(modoManual->obtenerMeta(), COL_X + 16.f, 220.f, 132.f, false, 0.f, 6.f);
    dibujarTexto("META", COL_X + 168.f, 246.f, 11, CIELO, Alineacion::Izquierda, false, 1.15f);
    float y = 274.f;
    for (const std::string& linea : dividirEnLineas("Ordena las fichas del 1 al 8 y deja el espacio libre al final.", 22)) {
        dibujarTexto(linea, COL_X + 168.f, y, 14, CIELO);
        y += 21.f;
    }

    dibujarBarraMensaje(584.f, false, "Haz clic en una ficha junto al espacio libre.");
}

void Aplicacion::dibujarConfigInteligente() {
    if (!modoInteligente) return;
    dibujarEncabezado("Modo inteligente", "Elige inicio y meta; A* calcula la ruta");

    dibujarTexto("Inicio", CONFIG_INICIO_X + CONFIG_LADO / 2.f, 126.f, 20, PORCELANA, Alineacion::Centro, true);
    dibujarTexto("Meta", CONFIG_META_X + CONFIG_LADO / 2.f, 126.f, 20, PORCELANA, Alineacion::Centro, true);

    dibujarTablero(modoInteligente->obtenerInicio(), CONFIG_INICIO_X, CONFIG_Y, CONFIG_LADO, true,
                   TABLERO_MARGEN, TABLERO_SEPARACION, -1, tableroSeleccionado == 0 ? casillaSeleccionada : -1);
    dibujarTablero(modoInteligente->obtenerMeta(), CONFIG_META_X, CONFIG_Y, CONFIG_LADO, true,
                   TABLERO_MARGEN, TABLERO_SEPARACION, -1, tableroSeleccionado == 1 ? casillaSeleccionada : -1);
    dibujarFlecha(450.f, CONFIG_Y + CONFIG_LADO / 2.f);

    dibujarBarraMensaje(574.f, true, "Toca una casilla y luego otra para intercambiarlas.");
}

void Aplicacion::dibujarSolucion() {
    if (!modoInteligente) return;
    dibujarEncabezado("Solución paso a paso",
                      "A* · " + std::to_string(modoInteligente->obtenerTotalPasos()) + " movimientos (óptima)");

    dibujarTablero(modoInteligente->obtenerTableroDelPaso(), TABLERO_X, TABLERO_Y, TABLERO_LADO, true,
                   TABLERO_MARGEN, TABLERO_SEPARACION, modoInteligente->obtenerPosicionPiezaMovida());

    // Tarjeta del paso con barra de progreso
    float paso = static_cast<float>(modoInteligente->obtenerPasoActual());
    float total = static_cast<float>(modoInteligente->obtenerTotalPasos());
    dibujarRectRedondeado(sf::FloatRect({COL_X, 104.f}, {COL_ANCHO, 130.f}), 22.f, PIZARRA);
    dibujarTexto("PASO", COL_X + 20.f, 128.f, 11, CIELO, Alineacion::Izquierda, false, 1.15f);
    std::string numeroPaso = std::to_string(modoInteligente->obtenerPasoActual());
    dibujarTexto(numeroPaso, COL_X + 20.f, 168.f, 44, PORCELANA, Alineacion::Izquierda, true);
    dibujarTexto("de " + std::to_string(modoInteligente->obtenerTotalPasos()),
                 COL_X + 20.f + medirAncho(numeroPaso, 44, true) + 10.f, 176.f, 20, CIELO);
    dibujarRectRedondeado(sf::FloatRect({COL_X + 20.f, 205.f}, {332.f, 10.f}), 5.f, HUECO);
    if (total > 0.f && paso > 0.f)
        dibujarRectRedondeado(sf::FloatRect({COL_X + 20.f, 205.f}, {332.f * paso / total, 10.f}), 5.f, AMBAR);

    // Meta + botones anterior/siguiente
    dibujarRectRedondeado(sf::FloatRect({COL_X, 250.f}, {152.f, 176.f}), 22.f, PIZARRA);
    dibujarTexto("META", COL_X + 16.f, 274.f, 11, CIELO, Alineacion::Izquierda, false, 1.15f);
    dibujarTablero(modoInteligente->obtenerMeta(), COL_X + 16.f, 290.f, 120.f, false, 0.f, 6.f);

    dibujarBarraMensaje(584.f, false, modoInteligente->estaTerminado()
                                          ? "¡Meta alcanzada!" : "Haz clic en el tablero para avanzar un paso.");
}

void Aplicacion::dibujarReporte() {
    dibujarEncabezado("Reporte de puntuaciones", "Ordenado de mayor a menor");
    std::vector<Jugador> reporte = puntuaciones.obtenerReporteOrdenado();

    if (reporte.empty()) {
        dibujarTexto("Aún no hay puntuaciones registradas.", 450.f, 300.f, 20, LAVANDA, Alineacion::Centro);
        return;
    }
    const sf::Color colores[3] = {AMBAR, CIELO, LAVANDA};
    for (std::size_t i = 0; i < reporte.size() && i < 7; ++i) {
        float y = 104.f + static_cast<float>(i) * 60.f;
        dibujarRectRedondeado(sf::FloatRect({28.f, y}, {844.f, 52.f}), 22.f, PIZARRA);
        dibujarCirculo(68.f, y + 26.f, 20.f, i < 3 ? colores[i] : HUECO);
        dibujarTexto(std::to_string(i + 1), 68.f, y + 26.f, 18, i < 3 ? TINTA : PORCELANA, Alineacion::Centro, true);
        dibujarTexto(reporte[i].obtenerAlias(), 108.f, y + 26.f, 18, PORCELANA, Alineacion::Izquierda, true);
        dibujarTexto(reporte[i].obtenerFecha(), 730.f, y + 26.f, 13, CIELO, Alineacion::Derecha);
        dibujarTexto(std::to_string(reporte[i].obtenerPuntos()), 850.f, y + 26.f, 24, PORCELANA,
                     Alineacion::Derecha, true);
    }
}

// ----------------------------------------------------------------------
// Botones de cada pantalla
// ----------------------------------------------------------------------

std::vector<Boton> Aplicacion::obtenerBotones() const {
    std::vector<Boton> botones;
    const EstiloBoton P = EstiloBoton::Primario, S = EstiloBoton::Secundario, C = EstiloBoton::Chip;
    switch (pantalla) {
    case Pantalla::MenuPrincipal:
        botones.push_back(crearBoton(290.f, 290.f, 320.f, 56.f, "Modo manual", Accion::IrManual, P));
        botones.push_back(crearBoton(290.f, 360.f, 320.f, 56.f, "Modo inteligente", Accion::IrInteligente, S));
        botones.push_back(crearBoton(290.f, 430.f, 320.f, 56.f, "Reporte de puntuaciones", Accion::IrReporte, S));
        botones.push_back(crearBoton(290.f, 500.f, 320.f, 56.f, "Salir", Accion::Salir, S));
        break;
    case Pantalla::PedirAlias:
        botones.push_back(crearBoton(300.f, 346.f, 300.f, 50.f, "Continuar", Accion::ConfirmarAlias, P));
        botones.push_back(crearBoton(300.f, 408.f, 300.f, 46.f, "Volver", Accion::VolverMenu, S));
        break;
    case Pantalla::SeleccionNivel:
        botones.push_back(crearBoton(50.f, 468.f, 370.f, 46.f, "Jugar Nivel 1", Accion::ElegirNivelUno, P));
        botones.push_back(crearBoton(480.f, 468.f, 370.f, 46.f, "Jugar Nivel 2", Accion::ElegirNivelDos, P));
        botones.push_back(crearBoton(330.f, 566.f, 240.f, 46.f, "Volver", Accion::VolverMenu, S));
        break;
    case Pantalla::JuegoManual: {
        bool puedeSugerir = modoManual && !modoManual->estaTerminado();
        botones.push_back(crearBoton(COL_X, 386.f, COL_ANCHO, 46.f, "Sugerir movimiento", Accion::Sugerir, P, puedeSugerir));
        botones.push_back(crearBoton(COL_X, 442.f, COL_ANCHO, 46.f, "Nuevo juego", Accion::NuevoJuego, S));
        botones.push_back(crearBoton(COL_X, 498.f, COL_ANCHO, 46.f, "Menú principal", Accion::VolverMenu, S));
        break;
    }
    case Pantalla::ConfigInteligente:
        botones.push_back(crearBoton(762.f, 39.f, 110.f, 34.f, "Menú", Accion::VolverMenu, C));
        botones.push_back(crearBoton(114.f, 476.f, 200.f, 46.f, "Inicio aleatorio", Accion::InicioAleatorio, S));
        botones.push_back(crearBoton(330.f, 476.f, 200.f, 46.f, "Meta clásica", Accion::MetaClasica, S));
        botones.push_back(crearBoton(546.f, 476.f, 240.f, 46.f, "Resolver con A*", Accion::Resolver, P));
        break;
    case Pantalla::SolucionInteligente:
        botones.push_back(crearBoton(762.f, 39.f, 110.f, 34.f, "Menú", Accion::VolverMenu, C));
        botones.push_back(crearBoton(COL_X + 168.f, 287.f, 204.f, 46.f, "< Anterior", Accion::PasoAnterior, S));
        botones.push_back(crearBoton(COL_X + 168.f, 343.f, 204.f, 46.f, "Siguiente >", Accion::PasoSiguiente, S));
        botones.push_back(crearBoton(COL_X, 442.f, COL_ANCHO, 46.f,
                                     reproduccionAutomatica ? "Pausar" : "Reproducir automático",
                                     Accion::Reproducir, P));
        botones.push_back(crearBoton(COL_X, 498.f, COL_ANCHO, 46.f, "Volver a configurar", Accion::VolverConfig, S));
        break;
    case Pantalla::Reporte:
        botones.push_back(crearBoton(330.f, 566.f, 240.f, 46.f, "Volver", Accion::VolverMenu, S));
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
                int ficha = modoManual->obtenerTablero().obtenerValor(modoManual->obtenerPosicionSugerida());
                mostrarMensaje("Pista: desliza el " + std::to_string(ficha) + " hacia el espacio libre.", false);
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
        mostrarMensaje("", false);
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

// Devuelve la casilla (0..8) cuya ficha contiene el punto, o -1 si no toca ninguna.
int Aplicacion::calcularCasilla(sf::Vector2f punto, float x, float y, float lado,
                                float margenInterno, float separacion) const {
    float celda = (lado - 2.f * margenInterno - 2.f * separacion) / Tablero::LADO;
    float radio = celda / 2.f;
    for (int posicion = 0; posicion < Tablero::TOTAL; ++posicion) {
        float cx = x + margenInterno + static_cast<float>(posicion % Tablero::LADO) * (celda + separacion) + radio;
        float cy = y + margenInterno + static_cast<float>(posicion / Tablero::LADO) * (celda + separacion) + radio;
        float dx = punto.x - cx, dy = punto.y - cy;
        if (dx * dx + dy * dy <= (radio + 4.f) * (radio + 4.f)) return posicion;
    }
    return -1;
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
                            " movimientos! +" + std::to_string(puntos) + " puntos (mínimo: " +
                            std::to_string(modoManual->obtenerMovimientosOptimos()) + ").";
        if (!guardado) texto += " No se pudo guardar el archivo.";
        mostrarMensaje(texto, !guardado);
    } else if (modoManual->haPerdido()) {
        sonidos.reproducirError();
        mostrarMensaje("Alcanzaste el límite de movimientos. Partida perdida (0 puntos).", true);
    }
}

void Aplicacion::clicEnJuegoManual(sf::Vector2f posicion) {
    if (!modoManual || modoManual->estaTerminado()) return;
    int casilla = calcularCasilla(posicion, TABLERO_X, TABLERO_Y, TABLERO_LADO, TABLERO_MARGEN, TABLERO_SEPARACION);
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
    int casilla = calcularCasilla(posicion, CONFIG_INICIO_X, CONFIG_Y, CONFIG_LADO, TABLERO_MARGEN, TABLERO_SEPARACION);
    if (casilla >= 0) {
        tablero = 0;
    } else {
        casilla = calcularCasilla(posicion, CONFIG_META_X, CONFIG_Y, CONFIG_LADO, TABLERO_MARGEN, TABLERO_SEPARACION);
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
        sf::FloatRect tablero({TABLERO_X, TABLERO_Y}, {TABLERO_LADO, TABLERO_LADO});
        if (tablero.contains(posicion) && modoInteligente->procesarClic(0)) {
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
    } else if (evento.is<sf::Event::Resized>()) {
        ajustarVista();
    } else if (const auto* clic = evento.getIf<sf::Event::MouseButtonPressed>()) {
        if (clic->button == sf::Mouse::Button::Left) manejarClic(ventana.mapPixelToCoords(clic->position));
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
    ventana.clear(FONDO);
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

// Mantiene el area logica de 900x640 y la centra en la ventana (con bandas si cambia la proporcion).
void Aplicacion::ajustarVista() {
    sf::Vector2u tamanio = ventana.getSize();
    float relacionVentana = static_cast<float>(tamanio.x) / static_cast<float>(tamanio.y);
    float relacionContenido = static_cast<float>(ANCHO_VENTANA) / static_cast<float>(ALTO_VENTANA);

    float ancho = 1.f, alto = 1.f, x = 0.f, y = 0.f;
    if (relacionVentana > relacionContenido) {          // ventana mas ancha: bandas a los lados
        ancho = relacionContenido / relacionVentana;
        x = (1.f - ancho) / 2.f;
    } else {                                            // ventana mas alta: bandas arriba y abajo
        alto = relacionVentana / relacionContenido;
        y = (1.f - alto) / 2.f;
    }
    sf::View vista(sf::FloatRect({0.f, 0.f}, {static_cast<float>(ANCHO_VENTANA), static_cast<float>(ALTO_VENTANA)}));
    vista.setViewport(sf::FloatRect({x, y}, {ancho, alto}));
    ventana.setView(vista);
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
