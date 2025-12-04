#include <stdio.h>

void mostrarTurnos(int *ptrTurno, int modoJuego, char jugador1[], char jugador2[]){ //Funcion que muestra los turnos
    int turno = *ptrTurno; 
    char *jugadorActual; //Variable para almacenar el jugador actual
    switch(modoJuego){
        case 1: //Modo solitario
        turno++; //Incrementa el turno
        printf("\n* Turno %d *\n", turno);
        break;       
        case 2: //Modo multijugador
        turno++; //Incrementa el turno
            if(turno % 2 != 0){ //Determina de quién es el turno
                jugadorActual = jugador1;
            } else{
                jugadorActual = jugador2;
            }
        printf("\n* Turno %d de %s *\n", (turno + 1) / 2, jugadorActual); //Muestra el numero de ronda y el jugador actual
        break;
    }
    *ptrTurno = turno; //Actualiza el valor del turno en el puntero
}