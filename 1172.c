/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Davi Callegario Caetano
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1172
Data        : 25/11/2026
Objetivo    : Susbstituição em vetor
Dificuldade : Fácil
Uso de IA   : Não
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

int main(){
int* vet;

vet = malloc(10 * sizeof(int));

    //Leitura dos valores
    for(int i=0;i < 10;i++){
        scanf("%d", (vet + i));
    }

    //Substituição dos valores
    for(int j=0;j < 10; j++){
        if(*(vet + j) <= 0){
            *(vet + j) = 1;
        }
    }

    //Impreimindo os valores
    for(int k=0;k < 10; k++){
        printf("X[%d] = %d\n", k, *(vet + k));
    }

    free(vet);
    return 0;
}