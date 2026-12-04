cmake_minimum_required(VERSION 3.26)
project(Puzzle8 LANGUAGES CXX)

set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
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
    src/ModoInteligente.cpp)
target_include_directories(logica PUBLIC src)

# ---------- SFML 3: se usa la instalada; si no existe, se descarga ----------
find_package(SFML 3 COMPONENTS Graphics Audio QUIET)
if(NOT SFML_FOUND)
    message(STATUS "SFML 3 no encontrada en el sistema: se descargara con FetchContent")
    include(FetchContent)
    FetchContent_Declare(SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.0.0
        GIT_SHALLOW ON
        SYSTEM)
    FetchContent_MakeAvailable(SFML)
endif()

# ---------- Juego ----------
add_executable(Puzzle8
    src/main.cpp
    src/Aplicacion.cpp
    src/GestorSonidos.cpp)
target_link_libraries(Puzzle8 PRIVATE logica SFML::Graphics SFML::Audio)

if(MINGW)
    target_link_options(Puzzle8 PRIVATE -static-libgcc -static-libstdc++)
endif()

# En Windows copia las DLL de SFML junto al ejecutable
if(WIN32)
    add_custom_command(TARGET Puzzle8 POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy -t $<TARGET_FILE_DIR:Puzzle8> $<TARGET_RUNTIME_DLLS:Puzzle8>
        COMMAND_EXPAND_LISTS)
endif()

# Copia la carpeta assets (fuentes) junto al ejecutable
add_custom_command(TARGET Puzzle8 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:Puzzle8>/assets)

# ---------- Pruebas de la logica (no necesitan SFML) ----------
add_executable(prueba_logica tests/prueba_logica.cpp)
target_link_libraries(prueba_logica PRIVATE logica)
