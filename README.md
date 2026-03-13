# Buscaminas en C 💣

Implementación del clásico juego Buscaminas desarrollada en lenguaje C utilizando SDL2 para la interfaz gráfica.

El juego genera un tablero con minas distribuidas aleatoriamente y permite al jugador revelar casillas o colocar banderas utilizando el mouse.

## Características

- Implementado completamente en C
- Interfaz gráfica usando SDL2
- Tablero generado aleatoriamente
- Sistema de banderas
- Revelado automático de casillas vacías mediante Flood Fill
- Dos condiciones de victoria
- Visualización por colores del estado de cada casilla

## Tamaño del tablero

Actualmente el tablero está configurado para:

10 x 10 casillas

La lógica del programa permite tamaños dinámicos, aunque esta funcionalidad se utilizó principalmente para pruebas y depuración.

## Minas

El tablero contiene aproximadamente:

20% de minas

En el tablero actual de 10x10 esto corresponde a:

20 minas

Las posiciones de las minas se generan aleatoriamente usando `rand()`.

## Controles

Mouse izquierdo → revelar casilla  
Mouse derecho → colocar o quitar bandera

## Condiciones de victoria

El jugador puede ganar de dos formas:

1. Revelar todas las casillas que **no contienen minas**
2. Colocar correctamente una **bandera en todas las minas**

## Derrota

Si el jugador revela una casilla con mina:

- Todas las minas se muestran en el tablero
- El juego deja de aceptar entradas
- El jugador debe presionar **X** para cerrar el programa

## Flood Fill

Cuando se revela una casilla con **0 minas adyacentes**, el juego expande automáticamente el área revelada usando un algoritmo de Flood Fill iterativo implementado con una cola.

## Representación visual

El tablero utiliza colores para representar el estado de cada casilla:

| Estado | Color |
|------|------|
| Casilla vacía | Gris claro |
| 1 mina cercana | Azul |
| 2 minas cercanas | Verde |
| 3 minas cercanas | Rojo |
| 4 minas cercanas | Azul oscuro |
| 5 minas cercanas | Marrón |
| 6 minas cercanas | Teal |
| 7 minas cercanas | Negro |
| 8 minas cercanas | Gris |
| Bandera | Amarillo |
| Mina | Fucsia |

## Estructura del proyecto

**main.c**

Controla el flujo principal del juego y la lectura de eventos de entrada.

**logica.c**

Contiene la lógica del juego:

- generación del tablero
- colocación de minas
- cálculo de vecinos
- algoritmo de flood fill

**interfaz.c**

Se encarga de la representación gráfica del tablero usando SDL2.

**utils.c**

Funciones auxiliares utilizadas por distintas partes del programa.

## Compilación

En sistemas Linux con SDL2 instalado:

gcc main.c logica.c interfaz.c utils.c -o buscaminas sdl2-config --cflags --libs

## Ejecutar

./buscaminas

## Autor

Muffinsaurio