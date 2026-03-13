#include <stdio.h>
#include <SDL2/SDL.h> // Libreria necesari para los inputs

#include "juego.h"
#include "logica.h"
#include "interfaz.h"

int main(){
    printf("Programa en linea... \n");

    // Inicilizar interfaz grafica
    if( !inicializar_SDL() ){
        printf("Error al inicializar SDL \n");
        return 0;
    }

    // Inicializar interfaz del juego
    JUEGO juego;
    juego.max_longitud = 700; // Maximo tamano de los pixeles del tablero
    
    printf("\nDeterminando dimensiones... \n");
    /*
    definir_dimensiones( &juego ); PENDIENTE: Y CONSTANTES
    */
    juego.cuadros_revelados = 0;
    juego.FIL = 10, juego.COL = 10;
    juego.Porcentaje_minas = .20;
    juego.MINAS =  juego.FIL * juego.COL * juego.Porcentaje_minas;
    
    juego_caracteristicas( &juego ); 

    // Crear el tablero del jugeo:
    if ( !crear_tablero( &juego ) ){
        printf("Error al crear el tablero... \n");
        terminar_SDL();
        return 0;
    }

    
    // Ciclo de juego
    printf("Iniciando ciclo del programa...\n");    
    SDL_Event event;
    int running = 1, movimiento = 1, juego_terminado = 0;
    int tipo_click = 0;

    int i = 0, j = 0; // Coordenadas del mouse
    while( running ){
        while( SDL_PollEvent( &event ) ){
            // Evento para detener el programa
            if( event.type == SDL_QUIT ){ 
                printf("\tEvento SDL_QUIT recibido, cerrando ciclo del programa...\n");
                running = 0;
            }

            //Evento para detectar el boton del mouse
            if( event.type == SDL_MOUSEBUTTONDOWN ){
                // Determinar que las coordenadas del mouse. En indices del arreglo
                i = event.button.y / ( juego.max_longitud / juego.FIL);
                j = event.button.x / ( juego.max_longitud / juego.FIL);

                // Click derecho: 
                if( event.button.button == 1 ){
                    tipo_click = 1;
                }
                // Click izquierdo
                else if( event.button.button == 3 ){
                    tipo_click = 3;
                }   
            }
        }
        
        // Si se realizo un click
        if( tipo_click && !juego_terminado ){
            printf("Movimiento: %d \t Coordenadas: [%d,%d] \t Accion:\n\t", movimiento, i, j );
            switch( juego_determinar_jugada( tipo_click, i, j, &movimiento, &juego ) ){
                case -1:
                    printf("Juego terminado: Para salir presione el X de la pantalla \n");                    
                    juego_revelar_minas( &juego );
                    juego_terminado = 1;
                    break;
                case 0:
                    printf("No hay ningun cambio \n");
                    break;
                case 1:
                    if( movimiento == 1 ) break; // Si es el primer movimiento no puede ganar xd
            
                    if( juego_determinar_victoria( &juego ) ){
                        printf("Ya gano! \n");
                        printf("Juego terminado: Para salir presione el X de la pantalla \n");                    
                        juego_terminado = 1;
                    }
                    break;
            }
            tipo_click = 0; // Regresa al estado normal
        }


        // Dibujar el tablero
        dibujar_tablero( &juego );
        SDL_Delay(16); // FPS
    }

    // Mostrar tablero oculto:
    printf("\nTablero oculto numeros final:\n");
    for( int i = 0 ; i < juego.FIL ; i++ ){
        for( int j = 0 ; j < juego.COL ; j++ ){
            printf("%d\t", juego.tablero[i][j].num );
        }
        printf("\n\n");
    }

    printf("\nTablero oculto marcado final:\n");
    for( int i = 0 ; i < juego.FIL ; i++ ){
        for( int j = 0 ; j < juego.COL ; j++ ){
            printf("%d ", juego.tablero[i][j].marcada );
        }
        printf("\n");
    }

    terminar_SDL();
    liberar_tablero( &juego );

    printf("Terminando programa...\n");
    return 0;
}