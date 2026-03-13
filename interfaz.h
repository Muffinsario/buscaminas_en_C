#ifndef INTERFAZ_H
#define INTERFAZ_H

#include "juego.h"

#include <SDL2/SDL.h> // Libreria del SDL

// Iniciliza los subsistemas SDL, ademas de crear el window y el renderer
int inicializar_SDL();

// Termina los subsistemas SDL, ademas de destruir el window y el renderer
void terminar_SDL();

// Dibuja el tablero del juego, en el estado en el que este
void dibujar_tablero( JUEGO *juego );

#endif