# 8-Puzzle con A* 

Juego del 8-puzzle en C++17 con interfaz gráfica (SFML 3), dos modos de juego,
dos niveles, sugerencias y solución paso a paso con el algoritmo **A\***, puntuaciones en archivo de texto y efectos de sonido.

**Integrantes:** 
Diego Sebastian Aguilera Macias
Diego Fernando Renovato Ramirez

## Requisitos
- Compilador C++17 (GCC/MinGW-w64, Clang o MSVC)
- CMake 3.26 o superior
- SFML 3.x (si CMake no la encuentra instalada, la descarga sola con FetchContent; requiere internet la primera vez)
- Fuente **Sora** (opcional, para el diseño original): copia `Sora-Regular.ttf` y `Sora-Bold.ttf` en `assets/` (ver `assets/LEEME.txt`). Si faltan, usa Segoe UI/Arial del sistema

## Compilar y ejecutar
```bash
cmake -S . -B build -G "MinGW Makefiles"   # o Ninja / Visual Studio; en VS Code basta "CMake: Configure"
cmake --build build
./build/bin/Puzzle8          # el archivo puntuaciones.txt se crea en la carpeta desde donde se ejecuta
```
En MSYS2 (MinGW64) puedes instalar SFML con `pacman -S mingw-w64-x86_64-sfml` si el paquete es la versión 3; si no, FetchContent la compila.

Pruebas de la lógica (sin ventana):
```bash
./build/bin/prueba_logica
```

## Cómo se juega
- **Modo manual:** captura tu alias → elige nivel → haz clic en una pieza junto al espacio libre para moverla. Botones: *Nuevo juego aleatorio* y *Sugerir movimiento* (resalta en amarillo la pieza a mover). Al ganar se suman puntos al alias en `puntuaciones.txt`.

- **Modo inteligente:** el inicio aparece aleatorio; haz clic en una casilla y luego en otra para intercambiarlas (en inicio o en meta). *Resolver con A\** valida los tableros (si la meta es inalcanzable avisa) y muestra la solución con *Anterior / Siguiente / Reproducir automático*.

- **Reporte de puntuaciones:** top 10 ordenado de mayor a menor.
- `Esc` regresa al menú.




