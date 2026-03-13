#ifndef LOGICA_H
#define LOGICA_H

#include "juego.h"

void definir_dimensiones( JUEGO *juego ); // Devuelve las dimensiones del tablero

int crear_tablero( JUEGO *juego ); // Crea el tablero oculto del juego

void liberar_tablero( JUEGO *juego ); // Libera el espacio de memoria del tablero oculto

void juego_caracteristicas( JUEGO *juego ); // Muestra los atributos del juego.


// Flood fill iterativo para revelar secciones del tablero
int Flood_fill_iterativo( int fil, int col , JUEGO *juego );

// Define es estado inicial del tablero: zona segura, minas y vecinos
void definir_estado_inicial( int fil, int col, JUEGO *juego ); 

// Determina el tipo de jugada que se realizo
int juego_determinar_jugada( int tipo_click, int i, int j, int *movimiento, JUEGO *juego );

int juego_determinar_victoria( JUEGO *juego ); // Determina el estado del juego

// Revela todas las minas del tablero:
void juego_revelar_minas( JUEGO *juego );

#endif