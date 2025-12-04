#include <stdio.h>
#include <stdlib.h>

void lanzarDados(int *ptrDado, int guardarDados){ //Funcion para lanzar dados
    if (guardarDados == 0){
        *ptrDado = (rand() % 6) + 1; //Asigna un numero aleatorio solo si no esta guardado
    }
}