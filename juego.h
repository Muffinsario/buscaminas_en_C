#ifndef JUEGO_H
#define JUEGO_H

typedef struct {
    int i, j;
} COORDENADAS;         

typedef struct{   
    int num, marcada, bandera;
} CELDAS;

typedef struct{ // Objeto simple, representando el juego.
    // Caracteristicas del juego
    int FIL, COL;
    int max_longitud; // Longitud maxima del tablero en pxls
    
    int MINAS;    
    float Porcentaje_minas;

    CELDAS **tablero; // Tablero logico del juego.
    int cuadros_revelados;    
} JUEGO;

#endif