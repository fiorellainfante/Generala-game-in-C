#include <stdio.h>
#include <stdlib.h>
#define NUM_DADOS 5 //Cantidad de dados

int compararDadosNumero(int dados[], int numero){ //Funcion que suma los valores de los dados que coincidan con el numero
    int suma = 0;
    for (int i = 0; i < NUM_DADOS; i++){
        if (dados[i] == numero){
            suma += numero; //Si el dado vale el numero especificado, sumar el numero
        }
    }
    return suma; //Puntaje por la suma del numero (depende de cuantas veces se repita el numero)
}

int compararDadosEscalera(int dados[]) { //(1-2-3-4-5) o (2-3-4-5-6)
    int condicion[6] = {0}; //Variable para marcar qué numeros estan presentes, 0 no, 1 si
    for (int i = 0; i < NUM_DADOS; i++) {
        if (dados[i] >= 1 && dados[i] <= 6) {
            condicion[dados[i] - 1] = 1; //Marca que el numero esta presente 
        }
    }
    //Verifica si cumple la escalera (1-2-3-4-5) o (2-3-4-5-6)
    if ((condicion[0] && condicion[1] && condicion[2] && condicion[3] && condicion[4]) ||
        (condicion[1] && condicion[2] && condicion[3] && condicion[4] && condicion[5])) {
        return 35; //Puntaje por escalera
    }
    return 0;
}

int compararDadosFull(int dados[]){ //3 dados iguales y 2 dados iguales
    int contador[6] = {0}; //Variable para almacenar la frecuencia de los dados
    int tresDadosIguales = 0, dosDadosIguales = 0; //Variables para verificar que cumple las dos condiciones
    for(int i = 0; i < NUM_DADOS; i++){
        contador[dados[i] - 1]++; //Analiza la frecuencia de cada número
    }
    for (int i = 0; i < 6; i++){
        if (contador[i] == 3) tresDadosIguales = 1; //Analiza si algun numero aparece 3 veces
        if (contador[i] == 2) dosDadosIguales = 1; //Analiza si algun numero aparece 2 veces
    }
    if (tresDadosIguales && dosDadosIguales){
        return 50; //Puntaje por full
    }
    return 0;
}

int compararDadosPoker(int dados[]) { //4 dados iguales y 1 distinto
    int contador[6] = {0}; //Variable para almacenar la frecuencia de los dados
    for (int i = 0; i < NUM_DADOS; i++) {
        contador[dados[i] - 1]++; //Analiza la frecuencia de cada número
    }
    for (int i = 0; i < 6; i++) {
        if (contador[i] == 4) { //Analiza si algun numero aparece 4 veces
            return 75; //Puntaje por poker
        }
    }
    return 0;
}

int compararDadosGenerala(int dados[]) //Todos los dados iguales
{
    int condicion = 0;
    for(int i = 0; i < NUM_DADOS; i++){
        if(dados[0] == dados[i]){ 
            condicion++; //Incrementa el valor de la variable si el primer dado es igual al resto
        }
        if(condicion == 5){
            return 100; //Puntaje por generala
        }
    }
    return 0;
}

int compararDadosDobleGenerala(int dados[]){ //Todos los dados iguales y haber hecho generala (lo especifico en el main)
    int condicion = 0;
    for(int i = 0; i < NUM_DADOS; i++){
        if(dados[0] == dados[i]){
            condicion++; //Incrementa el valor de la variable si el primer dado es igual al resto
        }
        if(condicion == 5){
            return 120; //Puntaje por doble generala
        }
    }
    return 0;
}