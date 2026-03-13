#include "logica.h" 

#include "juego.h"
#include "utils.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Direcciones
static int dir[8][2] = { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 }, { 1, 1 }, { -1, -1 }, { -1, 1 }, { 1, -1 }};


void definir_dimensiones( JUEGO *juego ){ // Devuelve las dimensiones del tablero
    int valido = 0;
    while( !valido ){
        valido = 1;
        printf("Introduce las filas: ");
        scanf("%d", &(juego->FIL));
        limpiar_buffer();

        if( ( juego->FIL <= 0 ) || ( juego->FIL > juego->max_longitud ) ){
            printf("ERROR: Dimension invalida \n");
            valido = 0;
        }
    }

    valido = 0;
    while( !valido ){
        valido = 1;
        printf("Introduce las columnas: ");
        scanf("%d", &(juego->COL));
        limpiar_buffer();

        if( ( juego->COL <= 0 ) || ( juego->COL > juego->max_longitud ) ){
            printf("ERROR: Dimension invalida \n");
            valido = 0;
        }
    }
}

int crear_tablero( JUEGO *juego ) { // Crea e inicializa el tablero oculto del juego
    printf("Creando tablero oculto...\n");
    juego->tablero = malloc( juego->FIL * sizeof( CELDAS* ) );
    
    if ( !juego->tablero ) { // Validar que hay memoria
        printf("Error al asignar memoria\n");
        return 0;
    }

    for (int i = 0; i < juego->FIL ; i++) {
        juego->tablero[i] = malloc( juego->COL * sizeof( CELDAS ));

        if ( !juego->tablero[i] ) {
            printf("Error al asignar memoria en fila %d...\n", i);

            // Liberar lo que ya se asigno
            for ( int j = 0; j < i; j++ ) {
                free(juego->tablero[j]);
            }
            free(juego->tablero);
            return 0;
        }
    }

    // Inicilizar tablero oculto:
    printf("Inicializando tablero oculto... \n");
    for( int i = 0 ; i < juego->FIL ; i++ ){
        for( int j = 0 ; j < juego->COL ; j++ ){
            juego->tablero[i][j].num = 0;
            juego->tablero[i][j].marcada = 0;
            juego->tablero[i][j].bandera = 0;
        }
    }

    return 1; // Si todo salio bien
}

void liberar_tablero( JUEGO *juego ){ // Libera el espacio de memoria del tablero oculto
    printf("Liberando tablero oculto... \n");
    for (int i = 0; i < juego->FIL; i++) {
        free( juego->tablero[i] ); 
    }
    free( juego->tablero );
}

void juego_caracteristicas( JUEGO *juego ){ // Muestra los atributos del juego.
    printf("Caracteristicas del juego: \n");
    printf("Dimensiones:\tFIL: %d COL: %d \n", juego->FIL, juego->COL);
    printf("Porcentaje de minas: %.2f \n", juego->Porcentaje_minas);
    printf("Numero total de minas: %d \n", juego->MINAS);
}

// Flood fill iterativo para revelar secciones del tablero
int Flood_fill_iterativo( int fil, int col , JUEGO *juego ){
    // Marcar la coordenada inical
    juego->tablero[fil][col].marcada = 1;
    juego->cuadros_revelados ++;

    // Si NO es un cero, NO expandimos
    if( juego->tablero[fil][col].num != 0 ) return 0;

    // Creamos la cola y encolamosal primero
    COORDENADAS cola[ juego->FIL * juego->COL ];
    cola[0].i = fil, cola[0].j = col;
     
    // Mientras la cola no este vacia...
    int head = 1, tail = 0;
    int k = 0, di = 0, dj = 0; 
    while( head > tail ){
        // Revisamos vecinos
        k = 0;
        while( k < 8 ){
            di = cola[tail].i + dir[k][0];
            dj = cola[tail].j + dir[k][1];

            // Si su vecino esta dentro de tablero y NO ha sido marcado...
            if( dentro_de_( di, dj, 0, juego->FIL-1, 0, juego->COL-1 ) 
                && !( juego->tablero[di][dj].marcada ) ){
                // Marcamos
                juego->tablero[di][dj].marcada = 1;
                juego->cuadros_revelados++;
                
                // Si es 0, encolamos
                if( juego->tablero[di][dj].num == 0 ){
                    cola[head].i = di;
                    cola[head].j = dj;
                    head++;
                }
            }
            k++;
        }
        tail++;
    }
    return 0;
}

// Define el estado inicial del juego: zona segura, minas y vecinos.
void definir_estado_inicial( int fil, int col, JUEGO *juego ){
    srand( time(NULL) ); // Inicializacion semilla random
    int contador_minas = 0, valido = 0; 

    int i = 0, j = 0;   // Variables coordenadas minas

    int k = 0, di = 0, dj = 0; // Variables vecinos minas

    while( contador_minas < juego->MINAS ){
        // Validar la creacion de la mina
        valido = 0;
        while( !valido ){
            // Determinar las coordenadas de una mina
            i = rand()%(juego->FIL);
            j = rand()%(juego->COL);

            // Si no es una mina, y no esta dentro de la zona segura
            if( !( dentro_de_( i, j, fil - 1, fil + 1, col - 1, col + 1 ) ) 
                && ( juego->tablero[i][j].num != -1 ) ){
                juego->tablero[i][j].num = -1;
                contador_minas++;
                valido = 1;
            }
            
        }

        // Determinar vecinos
        k = 0;
        while( k < 8 ){
            di = i + dir[k][0];
            dj = j + dir[k][1];

            if( dentro_de_( di, dj, 0, juego->FIL -1, 0, juego->COL -1 ) // Si esta dentro del tablero
                && ( juego->tablero[di][dj].num != -1 ) ){ // Y no sea una mina
                    juego->tablero[di][dj].num ++;
                }

            k++;
        }
    }

    // Revelar la zona segura
    Flood_fill_iterativo( fil, col, juego );
    // Supongo que paso juego sin el & pq ya es un puntero... creo xd
}

// Determina el tipo de jugada que se realizo
int juego_determinar_jugada( int tipo_click, int i, int j, int *movimiento, JUEGO *juego ){
    // Click derecho: 
    if( tipo_click == 1 ){
        // Si ya fue marcado: No hagas nada
        if( juego->tablero[i][j].marcada ){
            printf("Intentar revelar cuadro revelado \n");
            return 0;
        }

        //Si es una mina: Pierdes
        if( juego->tablero[i][j].num == -1 ){
            printf("Revelar una mina - Perder \n");
            juego->tablero[i][j].marcada = 1;
            return -1;
        }

        // Dependiendo del movieminto, cambia el tablero:
        if( *movimiento == 1 ){ // El primero define el estado incial
            printf("Determina el estado inicial \n");
            definir_estado_inicial( i, j, juego );
            (*movimiento)++;
            return 1;
        }
        else{ // Cualquier otro solo revela
            printf("Revelar cuadro y/o flood fill \n");
            Flood_fill_iterativo( i, j, juego );
            (*movimiento)++;
            return 1;
        }
    }

    // Click izquierdo
    else if( tipo_click == 3 ){
        // Si esta marcada, pero no es una bandera: No hagas nada
        if( juego->tablero[i][j].marcada && !juego->tablero[i][j].bandera ){
            printf("Intento colocar bandera sobre cuadro revelado \n");
            return 0;
        }

        // Si no esta marcada: Coloca una bandera y lo marcas
        if( !juego->tablero[i][j].marcada ){
            printf("Colocar bandera y marcar \n");
            juego->tablero[i][j].marcada = 1;
            juego->tablero[i][j].bandera = 1;
            return 1;
        }
        // Si el cuadro es una bandera: Se quita la bandera y se desmarca
        else if( juego->tablero[i][j].bandera ){
            printf("Quitar bandera y desmarcar \n");
            juego->tablero[i][j].marcada = 0;
            juego->tablero[i][j].bandera = 0;
            return 1;
        }
    }

    return 0;
}

int juego_determinar_victoria( JUEGO *juego ){ // Determina el estado del juego
    printf("1. Todos los cuadros estan revelados?: \n Numero de cuadros revelados: %d \n", juego->cuadros_revelados);
    printf("Cuadros necesarios para ganar: %d \n", ( juego->COL * juego->FIL ) - juego->MINAS );
    if( juego->cuadros_revelados == (( juego->COL * juego->FIL ) - juego->MINAS) ) return 1;

    printf("No se revelaron los cudros, entonces: Todas las minas con banderas: \n");
    for( int i = 0 ; i < juego->FIL ; i++ ){
        for( int j = 0 ; j < juego->COL ; j++ ){
            // Si no es una mina pero tiene bandera, esta mal bro
            if( juego->tablero[i][j].bandera && juego->tablero[i][j].num != -1 ){
                printf("Una cuadro que tiene bandera pero no es una mina en: [%d,%d] \n", i, j);
                return 0;
            }
            
            // Si una mina no tiene bandera: No gano
            if( juego->tablero[i][j].num == -1 && !juego->tablero[i][j].bandera ){
                printf("Una cuadro que tiene mina pero no bandera: [%d,%d] \n", i, j);
                return 0;
            }
        }
    }
    // Si todas las minas estan abanderadas, y todo lo demas no entonces gano
    return 1;
}

// Revela todas las minas del tablero:
void juego_revelar_minas( JUEGO *juego ){
    for( int i = 0 ; i < juego->FIL ; i++ ){
        for( int j = 0 ; j < juego->COL ; j++ ){
            if( juego->tablero[i][j].num == -1 ) juego->tablero[i][j].marcada = 1;
        }
    }
}