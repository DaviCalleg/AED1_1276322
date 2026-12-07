/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Davi Callegario Caetano
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1557
Data        : 25/11/2026
Objetivo    : Imprimir uma matriz de ordem dada por uma entrada
Dificuldade : Fácil
Uso de IA   : Ajuda na saída para o beecrowd (Formatação da largura)
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>


int main(){
    int N;
    scanf("%d", &N);

    while(N != 0){

        //Alocando a matriz
        int ** M;
        M = malloc(N * sizeof(int*));

            for(int j = 0;j < N; j++){
                M[j] = malloc(N *sizeof(int));
            }

        //Dando os valores para a matriz
         for(int i = 0; i < N; i++){
            for(int j = 0;j < N; j++){
                M[i][j] = pow(2, (j + i));
            }
        }


        //Descobrindo largura do maior dígito
        int maior = M[N-1][N-1];
        int largura = 0;

        while(maior > 0){
            maior /= 10;
            largura++;
        }

    

        //Imprimindo as matrizes
        for(int l = 0; l < N; l++){
            for(int m = 0 ; m < N; m++){
                if(m == (N-1)){
                    printf("%*d\n", largura, M[l][m]);
                }
                else{
                    printf("%*d ", largura,  M[l][m]);
                }
            }
        }
        printf("\n");

        //Desalocando a matriz
        for(int n = 0; n < N; n++){
            free(M[n]);
        }
        free(M);
        scanf("%d", &N);
    }
    return 0;
}