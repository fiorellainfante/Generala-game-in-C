#include <stdio.h>
#include <stdlib.h>
#include <time.h> //Para time()
#include "funciones/lanzarDados.c"
#include "funciones/mostrarTurnos.c"
#include "funciones/compararDados.c"
#define NUM_TURNOS 11 //Cantidad de turnos por partida
#define NUM_DADOS 5 //Cantidad de dados
#define JUGADOR1 0 
#define JUGADOR2 1 
#define UNO 1
#define DOS 2
#define TRES 3
#define CUATRO 4
#define CINCO 5
#define SEIS 6
#define ESCALERA 6
#define FULL 7
#define POKER 8
#define GENERALA 9
#define DOBLEGENERALA 10

int main(){
    srand(time(NULL)); //Semilla para sacar numeros aleatorios de los dados
    char jugador1[20]; //Nombre de jugador 1
    char jugador2[20]; //Nombre de jugador 2
    char anotar; //Variable para elegir que anotar
    int modoJuego = 0; //Modo de juego (1, un jugador / 2, dos jugadores)
    int turnosModoJuego = 0; //Cantidad de turnos dependiendo del modo de juego
    int turno = 0; //Turno actual
    int dados[NUM_DADOS] = {0}; //Los 5 dados
    int guardarDados[NUM_DADOS] = {0, 0, 0, 0, 0}; //0 genera un numero aleatorio del 1 al 6
    int lanzamientos = 3; //Cantidad de tiros de los dados
    int relanzar = 0; //Para saber si relanzar los dados
    int mantenerDados = 0; //Para saber si mantener los dados
    int turnoDeJugador = 0; //Revisa si el turno es de JUGADOR1(fila 0) o JUGADOR2(fila 1) defueAnotado
    //Revisa si cada categoria(11) fue anotada en la tabla (0 si, 1 no) las 2 filas corresponden a JUGADOR1 y JUGADOR2
    int fueAnotado[2][NUM_TURNOS] = {{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}}; 
    //Variables de la tabla JUGADOR1-JUGADOR2(indices 0-1)
    int uno[2] = {0, 0};
    int dos[2] = {0, 0};
    int tres[2] = {0, 0};
    int cuatro[2] = {0, 0};
    int cinco[2] = {0, 0};
    int seis[2] = {0, 0};
    int escalera[2] = {0, 0};
    int full[2] = {0, 0};
    int poker[2] = {0, 0};
    int generala[2] = {0, 0};
    int dobleGenerala[2] = {0, 0};
    int total[2] = {0, 0};
    char salir = 0; //Variable para salir del juego
    printf("* * * * * * * * * * * * * *\n"); //Inicio del programa
    printf("Bienvenido a la Generala \n");
    printf("* * * * * * * * * * * * * *\n"); 
    printf("Por favor, elige un modo de juego.\n(1) Solitario.\n(2) Dos jugadores.\n> "); //Elige modo de de juego
    scanf(" %d", &modoJuego); 
    while(1){
        switch(modoJuego){
            case 1: //Modo solitario
            turnosModoJuego = NUM_TURNOS; //11 turnos 
            printf("Ingrese el nombre del jugador: \n> ");
            scanf("%s", jugador1);
            break;
            case 2: //Modo multijugador
            turnosModoJuego = NUM_TURNOS * 2; //22 turnos
            printf("Ingrese el nombre del jugador 1: \n> ");
            scanf("%s", jugador1);
            printf("Ingrese el nombre del jugador 2: \n> ");
            scanf("%s", jugador2);
            break;
            default:
            printf("Por favor, ingresa (1) o (2).\n> ");
            scanf(" %d", &modoJuego);
            continue;
        }
    break;
    }
    while(turno < turnosModoJuego){ //Empieza la partida, se ejecuta durante los turnos
        mostrarTurnos(&turno, modoJuego, jugador1, jugador2); //Funcion que muestra los turnos
        while(lanzamientos > 0){ //Se ejecuta mientras queden lanzamientos
            printf("\nDados: \n"); 
            for(int i = 0; i < NUM_DADOS; i++){ //Muestra los dados que se lanzaron
                lanzarDados(&dados[i], guardarDados[i]);
                printf("[%d] ", dados[i]);
            }
            lanzamientos--; //Disminuye los lanzamientos
            for(int i = 0; i < NUM_DADOS; i++){ //Reinicia los valores de los dados
                guardarDados[i] = 0;
            }
            printf("\n\n(1) Volver a lanzar dados(%d tiros restantes).\n(2) Anotar en la tabla.\n> ", lanzamientos);
            scanf(" %d", &relanzar);
            switch (relanzar){
                case 1: //Si elige relanzar
                if(lanzamientos > 0){ //Mientras queden lanzamientos
                    printf("\nIngresar los dados a mantener.\n\n");
                    for(int i = 0; i < NUM_DADOS; i++){ //Muestra las opciones que se pueden mantener
                        printf("(%d)-[%d]\n", i+1, dados[i]);
                    }
                    printf("(0)-Dejar de guardar dados.\n");
                    while(1){ //Ciclo para seleccionar los dados a mantener
                        printf("> ");
                        scanf(" %d", &mantenerDados);
                        if(mantenerDados == 0){ //Si elige 0, deja de guardar dados
                            break;
                        }
                        if(mantenerDados < 1 || mantenerDados > 5){ //Si no se ingresa un numero válido, vuelve a elegir
                            printf("Presionaste una tecla equivocada, vuelve a elegir.\n");
                            continue;
                        }
                        guardarDados[mantenerDados - 1] = 1; //Ajusta el índice de guardarDados
                    }    
                }
                break; 
                default: //Si ingresa algo que no sea 1
                lanzamientos = 0; //Hace que el ciclo termine
                break;
            }
            relanzar = 0; // Reinicia el valor de la variable para la siguiente iteración
        }
        switch(modoJuego) { //Revisa a que jugador le toca
            case 1: //Modo solitario
            turnoDeJugador = JUGADOR1; //La variable turnoDeJugador almacena el turno del JUGADOR1
            break;
            case 2: //Modo multijugador
            if(turno%2 != 0){ //Si el turno es impar turnoDeJugador almacena el turno del JUGADOR1
                turnoDeJugador = JUGADOR1;
            }
            else{ //Si el turno es par turnoDelJugador almacena el turno del JUGADOR2
                turnoDeJugador = JUGADOR2;
            }
        }
        if(fueAnotado[turnoDeJugador][0]){ //Si en el turno del jugador todavia no fue marcado UNO
            if(compararDadosNumero(dados, UNO)){ //Si UNO aparece al menos una vez mostrar opcion de anotar el puntaje
                printf("\n(1) Anotar %d en UNO.\n", compararDadosNumero(dados, UNO));
            } else{ //Si el UNO no aparece
                printf("(1) Tachar UNO.\n");
            }
        }
        if(fueAnotado[turnoDeJugador][1]){ //Si en el turno del jugador todavia no fue marcado DOS
            if(compararDadosNumero(dados, DOS)){ //Si DOS aparece al menos una vez mostrar opcion de anotar el puntaje
                printf("(2) Anotar %d en DOS.\n", compararDadosNumero(dados, DOS)); 
            } else{ //Si el DOS no aparece
                printf("(2) Tachar DOS.\n");
            }
        }
        if(fueAnotado[turnoDeJugador][2]){ //Si en el turno del jugador todavia no fue marcado TRES
            if(compararDadosNumero(dados, TRES)){ //Si TRES aparece al menos una vez mostrar opcion de anotar el puntaje
                printf("(3) Anotar %d en TRES.\n", compararDadosNumero(dados, TRES)); 
            } else{ //Si el TRES no aparece
                printf("(3) Tachar TRES.\n");
            }
        }
        if(fueAnotado[turnoDeJugador][3]){ //Si en el turno del jugador todavia no fue marcado CUATRO
            if(compararDadosNumero(dados, CUATRO)){ //Si CUATRO aparece al menos una vez mostrar opcion de anotar el puntaje
                printf("(4) Anotar %d en CUATRO.\n", compararDadosNumero(dados, CUATRO)); 
            } else{ //Si el CUATRO no aparece
                printf("(4) Tachar CUATRO.\n");
            }
        }
        if(fueAnotado[turnoDeJugador][4]){ //Si en el turno del jugador todavia no fue marcado CINCO
            if(compararDadosNumero(dados, CINCO)){ //Si CINCO aparece al menos una vez mostrar opcion de anotar el puntaje
                printf("(5) Anotar %d en CINCO.\n", compararDadosNumero(dados, CINCO)); 
            } else{ //Si el CINCO no aparece
                printf("(5) Tachar CINCO.\n");
            }
        }
        if(fueAnotado[turnoDeJugador][5]){ //Si en el turno del jugador todavia no fue marcado SEIS
            if(compararDadosNumero(dados, SEIS)){ //Si SEIS aparece al menos una vez mostrar opcion de anotar el puntaje
                printf("(6) Anotar %d en SEIS.\n", compararDadosNumero(dados, SEIS)); 
            } else{ //Si el SEIS no aparece
                printf("(6) Tachar SEIS.\n");
            }
        }
        if(fueAnotado[turnoDeJugador][ESCALERA]){ //Si en el turno del jugador todavia no fue marcada ESCALERA
            if(compararDadosEscalera(dados)){ //Si se hizo ESCALERA mostrar opcion de anotar el puntaje
                printf("(E) Anotar %d en ESCALERA.\n", compararDadosEscalera(dados)); 
            } else{ //Si no se hizo ESCALERA
                printf("(E) Tachar ESCALERA.\n");
            }
        }
        if(fueAnotado[turnoDeJugador][FULL]){ //Si en el turno del jugador todavia no fue marcado FULL
            if(compararDadosFull(dados)){ //Si se hizo FULL mostrar opcion de anotar el puntaje
                printf("(F) Anotar %d en FULL.\n", compararDadosFull(dados)); 
            } else{ //Si no se hizo FULL
                printf("(F) Tachar FULL.\n");
            }
        }
        if(fueAnotado[turnoDeJugador][POKER]){ //Si en el turno del jugador todavia no fue marcado POKER
            if(compararDadosPoker(dados)){ //Si se hizo POKER mostrar opcion de anotar el puntaje
                printf("(P) Anotar %d en POKER.\n", compararDadosPoker(dados));
            } else{ //Si no se hizo POKER
                printf("(P) Tachar POKER.\n");
            }
        }    
        if(fueAnotado[turnoDeJugador][GENERALA]){ //Si en el turno del jugador todavia no fue marcada GENERALA
            if(compararDadosGenerala(dados)){ //Si se hizo GENERALA mostrar opcion de anotar el puntaje
                printf("(G) Anotar %d en GENERALA.\n", compararDadosGenerala(dados));
            } else{ //Si no se hizo GENERALA
                printf("(G) Tachar GENERALA.\n");
            }
        }
        if(fueAnotado[turnoDeJugador][DOBLEGENERALA]){ //Si en el turno del jugador todavia no fue marcada DOBLEGENERALA
        //Si en el turno del jugador todavia no fue marcada GENERALA
            if(fueAnotado[turnoDeJugador][GENERALA] == 0 && generala[turnoDeJugador] != 0){
                if(compararDadosDobleGenerala(dados)){ //Si se hizo DOBLEGENERALA mostrar opcion de anotar el puntaje
                    printf("(D) Anotar %d en DOBLE GENERALA.\n", compararDadosDobleGenerala(dados)); 
                } else{ //Si no se hizo DOBLEGENERALA
                    printf("(D) Tachar DOBLE GENERALA.\n");
                }
            } else{ //Si no se hizo GENERALA
                printf("(D) Tachar DOBLE GENERALA.\n");
            }
        }      
        while(1){ //Ciclo para anotar
            printf("> ");
            scanf(" %c", &anotar);
            switch(anotar){ //Anota dependiendo de que caracter se introduzca
                case '1': 
                if(fueAnotado[turnoDeJugador][0]){ //Si la variable es verdadera(1)
                    fueAnotado[turnoDeJugador][0] = 0; //Cambia el valor de la variable a falsa(0)
                    uno[turnoDeJugador] = compararDadosNumero(dados, UNO); //Se anota el puntaje en uno
                } else{ //Si la variable es falsa (ya se habia anotado en la tabla)
                    printf("Presionaste una tecla equivocada, vuelve a elegir.\n");
                    continue;
                }
                break;
                case '2':
                if(fueAnotado[turnoDeJugador][1]){ //Si la variable es verdadera(1)
                    fueAnotado[turnoDeJugador][1] = 0; //Cambia el valor de la variable a falsa(0)
                    dos[turnoDeJugador] = compararDadosNumero(dados, DOS); //Se anota el puntaje en dos
                } else{ //Si la variable es falsa (ya se habia anotado en la tabla)
                    printf("Presionaste una tecla equivocada, vuelve a elegir.\n");
                    continue;
                }
                break;
                case '3':
                if(fueAnotado[turnoDeJugador][2]){ //Si la variable es verdadera(1)
                    fueAnotado[turnoDeJugador][2] = 0; //Cambia el valor de la variable a falsa(0)
                    tres[turnoDeJugador] = compararDadosNumero(dados, TRES); //Se anota el puntaje en tres
                } else{ //Si la variable es falsa (ya se habia anotado en la tabla)
                    printf("Presionaste una tecla equivocada, vuelve a elegir.\n");
                    continue;
                }
                break;
                case '4':
                if(fueAnotado[turnoDeJugador][3]){ //Si la variable es verdadera(1)
                    fueAnotado[turnoDeJugador][3] = 0; //Cambia el valor de la variable a falsa(0)
                    cuatro[turnoDeJugador] = compararDadosNumero(dados, CUATRO); //Se anota el puntaje en cuatro
                } else{ //Si la variable es falsa (ya se habia anotado en la tabla)
                    printf("Presionaste una tecla equivocada, vuelve a elegir.\n");
                    continue;
                }
                break;
                case '5':
                if(fueAnotado[turnoDeJugador][4]){ //Si la variable es verdadera(1)
                    fueAnotado[turnoDeJugador][4] = 0; //Cambia el valor de la variable a falsa(0)
                    cinco[turnoDeJugador] = compararDadosNumero(dados, CINCO); //Se anota el puntaje en cinco
                } else{ //Si la variable es falsa (ya se habia anotado en la tabla)
                    printf("Presionaste una tecla equivocada, vuelve a elegir.\n");
                    continue;
                }
                break;
                case '6':
                if(fueAnotado[turnoDeJugador][5]){ //Si la variable es verdadera(1)
                    fueAnotado[turnoDeJugador][5] = 0; //Cambia el valor de la variable a falsa(0)
                    seis[turnoDeJugador] = compararDadosNumero(dados, SEIS); //Se anota el puntaje en seis
                } else{ //Si la variable es falsa (ya se habia anotado en la tabla)
                    printf("Presionaste una tecla equivocada, vuelve a elegir.\n");
                    continue;
                }
                break;
                case 'E':                
                case 'e':
                if(fueAnotado[turnoDeJugador][ESCALERA]){ //Si la variable es verdadera(1)
                    fueAnotado[turnoDeJugador][ESCALERA] = 0; //Cambia el valor de la variable a falsa(0)
                    escalera[turnoDeJugador] = compararDadosEscalera(dados); //Se anota el puntaje en escalera
                } else{ //Si la variable es falsa (ya se habia anotado en la tabla)
                    printf("Presionaste una tecla equivocada, vuelve a elegir.\n");
                    continue;
                }
                break;
                case 'F':
                case 'f':
                if(fueAnotado[turnoDeJugador][FULL]){ //Si la variable es verdadera(1)
                    fueAnotado[turnoDeJugador][FULL] = 0; //Cambia el valor de la variable a falsa(0)
                    full[turnoDeJugador] = compararDadosFull(dados); //Se anota el puntaje en full
                } else{ //Si la variable es falsa (ya se habia anotado en la tabla)
                    printf("Presionaste una tecla equivocada, vuelve a elegir.\n");
                    continue;
                }
                break;
                case 'P':
                case 'p':
                if(fueAnotado[turnoDeJugador][POKER]){ //Si la variable es verdadera(1)
                    fueAnotado[turnoDeJugador][POKER] = 0; //Cambia el valor de la variable a falsa(0)
                    poker[turnoDeJugador] = compararDadosPoker(dados); //Se anota el puntaje en poker
                } else{ //Si la variable es falsa (ya se habia anotado en la tabla)
                    printf("Presionaste una tecla equivocada, vuelve a elegir.\n");
                    continue;
                }
                break;
                case 'G':
                case 'g':
                if(fueAnotado[turnoDeJugador][GENERALA]){ //Si la variable es verdadera(1)
                    fueAnotado[turnoDeJugador][GENERALA] = 0; //Cambia el valor de la variable a falsa(0)
                    generala[turnoDeJugador] = compararDadosGenerala(dados); //Se anota el puntaje en generala
                } else{ //Si la variable es falsa (ya se habia anotado en la tabla)
                    printf("Presionaste una tecla equivocada, vuelve a elegir.\n");
                    continue;
                }
                break;
                case 'D':
                case 'd':
                if(fueAnotado[turnoDeJugador][DOBLEGENERALA]){ //Si la variable es verdadera(1)
                    fueAnotado[turnoDeJugador][DOBLEGENERALA] = 0; //Cambia el valor de la variable a falsa(0)
                    dobleGenerala[turnoDeJugador] = compararDadosDobleGenerala(dados); //Se anota el puntaje en dobleGenerala
                } else{ //Si la variable es falsa (ya se habia anotado en la tabla)
                    printf("Presionaste una tecla equivocada, vuelve a elegir.\n");
                    continue;
                }
                break;
                default: //Si ingresa otro caracter
                printf("Presionaste una tecla equivocada, vuelve a elegir.\n");
                continue;
            }
            break;
        }
        //Se actualiza el total del jugador en cada turno
        total[turnoDeJugador] = uno[turnoDeJugador] + dos[turnoDeJugador] + tres[turnoDeJugador] + cuatro[turnoDeJugador] + cinco[turnoDeJugador] + seis[turnoDeJugador] + escalera[turnoDeJugador] + full[turnoDeJugador] + poker[turnoDeJugador] + generala[turnoDeJugador] + dobleGenerala[turnoDeJugador];
        printf("\n*************************************\n"); //Muestra el puntaje
        if(fueAnotado[turnoDeJugador][0] || uno[turnoDeJugador] > 0){ //Si todavia no fue marcado(0) o se anoto un puntaje
            printf("[1] : %d\n", uno[turnoDeJugador]);
        } else{ //Si fue tachado
            printf("[1] : X\n");
        }
        if(fueAnotado[turnoDeJugador][1] || dos[turnoDeJugador] > 0){ //Si todavia no fue marcado(0) o se anoto un puntaje
            printf("[2] : %d\n", dos[turnoDeJugador]);
        } else{ //Si fue tachado 
            printf("[2] : X\n");
        }
        if(fueAnotado[turnoDeJugador][2] || tres[turnoDeJugador] > 0){ //Si todavia no fue marcado(0) o se anoto un puntaje
            printf("[3] : %d\n", tres[turnoDeJugador]);
        } else{ //Si fue tachado
            printf("[3] : X\n");
        }
        if(fueAnotado[turnoDeJugador][3] || cuatro[turnoDeJugador] > 0){ //Si todavia no fue marcado(0) o se anoto un puntaje
            printf("[4] : %d\n", cuatro[turnoDeJugador]);
        } else{ //Si fue tachado
            printf("[4] : X\n");
        }
        if(fueAnotado[turnoDeJugador][4] || cinco[turnoDeJugador] > 0){ //Si todavia no fue marcado(0) o se anoto un puntaje
            printf("[5] : %d\n", cinco[turnoDeJugador]);
        } else{ //Si fue tachado
            printf("[5] : X\n");
        }
        if(fueAnotado[turnoDeJugador][5] || seis[turnoDeJugador] > 0){ //Si todavia no fue marcado(0) o se anoto un puntaje
            printf("[6] : %d\n", seis[turnoDeJugador]);
        } else{ //Si fue tachado
            printf("[6] : X\n");
        }
        if(fueAnotado[turnoDeJugador][ESCALERA] || escalera[turnoDeJugador] > 0){ //Si todavia no fue marcado(0) o se anoto un puntaje
            printf("\nESCALERA : %d\n", escalera[turnoDeJugador]);
        } else{ //Si fue tachado
            printf("\nESCALERA : X\n");
        }
        if(fueAnotado[turnoDeJugador][FULL] || full[turnoDeJugador] > 0){ //Si todavia no fue marcado(0) o se anoto un puntaje
            printf("FULL : %d\n", full[turnoDeJugador]);
        } else{ //Si fue tachado
            printf("FULL : X\n");
        }
        if(fueAnotado[turnoDeJugador][POKER] || poker[turnoDeJugador] > 0){ //Si todavia no fue marcado(0) o se anoto un puntaje
            printf("POKER : %d\n", poker[turnoDeJugador]);
        } else{ //Si fue tachado
            printf("POKER : X\n");
        }
        if(fueAnotado[turnoDeJugador][GENERALA] || generala[turnoDeJugador] > 0){ //Si todavia no fue marcado(0) o se anoto un puntaje
            printf("GENERALA : %d\n", generala[turnoDeJugador]);
        } else{ //Si fue tachado
            printf("GENERALA : X\n");
        }
        if(fueAnotado[turnoDeJugador][DOBLEGENERALA] || dobleGenerala[turnoDeJugador] > 0){ //Si todavia no fue marcado(0) o se anoto un puntaje
            printf("DOBLE GENERALA : %d\n", dobleGenerala[turnoDeJugador]);
        } else{ //Si fue tachado
            printf("DOBLE GENERALA : X\n");
        }
        printf("\nTotal : %d\n", total[turnoDeJugador]); //Muestra el puntaje total del turno
        printf("**************************************\n");
        lanzamientos = 3; //Reinicia lanzamientos
        for(int i = 0; i < NUM_DADOS; i++){ //Reinicia valor de dados
            guardarDados[i] = 0;
        }
    }
    switch(modoJuego){ //Resultados de la partida
        case 1: //Modo solitario
            printf("\n* Puntaje total de %s: %d. *\n", jugador1, total[JUGADOR1]);
        break;
        case 2: //Modo multijugador
            if(total[JUGADOR1] > total[JUGADOR2]){
                printf("\n* El ganador es %s, con un puntaje total de %d. *\n", jugador1, total[JUGADOR1]);
                printf("\n* El perdedor es %s, con un puntaje total de %d. *\n", jugador2, total[JUGADOR2]);
            } else if(total[JUGADOR1] == total[JUGADOR2]){
                printf("\nHay empate.\n");
            } else{
                printf("\n¡Felicidades, %s! Ganaste con un puntaje final de %d.\n", jugador2, total[JUGADOR2]);
                printf("\nMejor suerte la próxima, %s. Tu un puntaje final es de %d.\n", jugador1, total[JUGADOR1]);
            }
        break;
    }
    printf("\n* FIN DE LA PARTIDA *\n"); //Fin del programa
    printf("Pulsa cualquier tecla para salir del programa.\n> ");
    scanf(" %d", &salir);
    return 0;
}