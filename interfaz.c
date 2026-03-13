#include "interfaz.h"

#include "juego.h" 

#include <stdio.h>
#include <SDL2/SDL.h> // Libreria del SDL

static SDL_Window *window;
static SDL_Renderer *renderer;

static int colores[11][3] = { // Colores que representaran numeros, banderas y minas
    { 192, 192, 192 },  // Planteado    0
    { 0, 0, 255 },      // Azul         1
    { 0, 128, 0 },      // Verde        2
    { 255, 0, 0 },      // Rojo         3
    { 0, 0, 128 },      // Azul oscuro  4

    { 128, 0, 0 },      // Marron       5
    { 0, 128, 128 },    // Teal         6
    { 0, 0, 0 },        // Negro        7
    { 128, 128, 128 },  // Gris         8

    { 255, 255, 0 },    // Amarillo     - Bandera
    { 255, 0, 255 },    // Fiusha       -1 Bomba
};

// Iniciliza los subsistemas SDL, ademas de crear el window y el renderer
int inicializar_SDL(){
    // Inicializar los subsistemas SDL:
    printf("Inicializando SDL... \n");
    if ( SDL_Init(SDL_INIT_VIDEO) != 0 ) { // Validar la inicializacion del SDL
        printf("Error al inicializar SDL: %s\n", SDL_GetError());
        return 0;
    }

    // Crear y validar la Window
    printf("Creando window y renderer... \n");
    window = SDL_CreateWindow(
        "SDL Inputs",           // Nombre de la ventana
        SDL_WINDOWPOS_CENTERED, // Posicion de la ventana
        SDL_WINDOWPOS_CENTERED,
        700, 700,               // Largo y alto de la ventana
        0                       // Flags de la ventana    
    );

    if ( window == NULL ) { // Validar la creacion de la ventana
        printf("Error al crear window: %s\n", SDL_GetError());
        SDL_Quit();
        return 0;
    }
    printf("\tVentana creada correctamente... \n");

    // Crear y validar el renderer
    renderer = SDL_CreateRenderer(
        window,                 // En que ventana dibujara
        -1,                     // El primer driver disponible
        SDL_RENDERER_SOFTWARE   // Especificar que el cpu dibuje
    );

    if ( renderer == NULL ) { // Validar la creacion del renderer
        printf("Error al crear renderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 0;
    }
    printf("\tRenderer creado correctamente... \n");
    
    return 1; // Si todo salio bien
}

// Termina los subsistemas SDL, ademas de destruir el window y el renderer
void terminar_SDL(){
    // Liberar el window y el render
    printf("Liberando window y renderer...\n");
    SDL_DestroyRenderer( renderer );
    SDL_DestroyWindow( window );

    // Terminar los subsistemas SDL:
    printf("Terminando SDL... \n");
    SDL_Quit();
} 

// Dibuja el tablero del juego, en el estado en el que este
void dibujar_tablero( JUEGO *juego ) {
    // 1. Dibujar toda la ventana
    SDL_SetRenderDrawColor( renderer , 110, 100, 70, 255); // Determina el color del render, RGB y A
    SDL_RenderClear( renderer );// llena la pantalla con el color anterior


    // 2. Dibujar el fondo del tablero:
    int x_inicial = 0, y_inicial = 0; // Desde donde se empezara a dibujar el tablero

    SDL_Rect cuadro = { x_inicial, y_inicial, juego->max_longitud, juego->max_longitud };
    SDL_SetRenderDrawColor( renderer, 255, 255, 255, 255 ); // Fondo blanco
    SDL_RenderFillRect( renderer, &cuadro );

    // 3. Determinar la caracteristicas de cada cuadrado individual. 
    // ( Suponiendo que es un tablero NxN, y no NxM)
    
    // Longitud
    int longitud = juego->max_longitud / juego->FIL ;
    cuadro.w = longitud;
    cuadro.h = longitud;

    // Color de los bordes
    SDL_SetRenderDrawColor( renderer, 0, 0, 0, 255 ); // Negro

    // 4. Dibujar gradilla:
    for( int i = 0 ; i < juego->FIL ; i++ ){
        for( int j = 0 ; j < juego->COL ; j++ ){
            // Pocision del cuadrado
            cuadro.x = ( j * longitud + x_inicial );
            cuadro.y = ( i * longitud + y_inicial );
            

            if( juego->tablero[i][j].marcada ){
                // Caso especial si es una bandera
                if( juego->tablero[i][j].bandera ){
                    SDL_SetRenderDrawColor( renderer, 
                        colores[9][0],
                        colores[9][1], 
                        colores[9][2], 255 );
                }
                // Caso especial si es una mina
                else if( juego->tablero[i][j].num == -1 ){
                    SDL_SetRenderDrawColor( renderer, 
                        colores[10][0],
                        colores[10][1], 
                        colores[10][2], 255 );
                }
                else{
                    SDL_SetRenderDrawColor( renderer, 
                        colores[ juego->tablero[i][j].num ][0],
                        colores[ juego->tablero[i][j].num ][1], 
                        colores[ juego->tablero[i][j].num ][2], 255 ); // Volver al color negro
                }
                SDL_RenderFillRect( renderer, &cuadro );
                SDL_SetRenderDrawColor( renderer, 0, 0, 0, 255 ); // Volver al color negro
            }
            else 
                SDL_RenderDrawRect( renderer, &cuadro );
        }    
    }

    // 5. Presentar. Mostrar la ventana que dibujaste
    SDL_RenderPresent( renderer );
}