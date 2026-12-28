# Pong en C++ con SFML

Version de escritorio del clasico Pong, escrita en C++17 con SFML 3 como proyecto de practica. Dos personas comparten el teclado y la ventana.

## Estado

El proyecto esta en construccion. Esta primera etapa abre una ventana fija de 800x600 con fondo oscuro que se cierra con la X o con la tecla Esc.

## Requisitos

- CMake 3.28 o superior
- Un compilador con soporte de C++17 (GCC o Clang)
- SFML 3 (en Arch Linux: `sudo pacman -S sfml`)

## Compilar y ejecutar

Desde la raiz del proyecto:

```bash
cmake -B build -S .
cmake --build build
./build/pong
```

## Organizacion

- `include/`: cabeceras del proyecto.
- `src/`: implementacion y punto de entrada.
- `assets/`: recursos (fuentes y sus licencias).
- `build/`: archivos generados por CMake; no se versiona.
