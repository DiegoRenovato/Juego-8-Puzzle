cmake_minimum_required(VERSION 3.16)
project(Puzzle8 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

if(MSVC)
    add_compile_options(/utf-8 /W3)
else()
    add_compile_options(-Wall -Wextra)
endif()

# ---------- Logica del juego (sin librerias graficas) ----------
add_library(logica STATIC
    src/Tablero.cpp
    src/BuscadorAEstrella.cpp
    src/Jugador.cpp
    src/GestorPuntuaciones.cpp
    src/ModoManual.cpp
    src/ModoInteligente.cpp
)
target_include_directories(logica PUBLIC src)

# ---------- Juego ----------
add_executable(Puzzle8 src/main.cpp src/Consola.cpp)
target_link_libraries(Puzzle8 PRIVATE logica)
