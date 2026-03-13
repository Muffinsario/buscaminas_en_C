#include "utils.h"

#include <stdio.h>
#include <unistd.h>

void limpiar_pantalla(){
    printf("\033[H\033[J"); // Limpiar la pantalla
}

void mostrar_esperar( float n ){
    fflush( stdout );
    usleep(n * 1000000);
}

void limpiar_buffer(){
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

// Determina si un numero se encuentra dentro de un cuadrado fijo.
int dentro_de_( int i, int j, int min_i, int max_i, int min_j, int max_j ){
    return ( ( ( i >= min_i ) && ( i <= max_i ) ) && ( ( j >= min_j ) && ( j <= max_j ) ) );
}