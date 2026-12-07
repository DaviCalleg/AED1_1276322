/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Davi Callegario Caetano
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1069
Data        : 30/11/2026
Objetivo    : Implementar uma pilha para um sistema de busca de diamantes
Dificuldade : Fácil
Uso de IA   : sem uso de IA!!
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

//Estrutura de pilha
typedef struct pilha Tpilha;

struct pilha{
    Tpilha * prox;
};
void push(Tpilha * cabeca){
    Tpilha * novo;
    novo = malloc(sizeof(Tpilha));
    novo->prox = cabeca->prox;
    cabeca->prox = novo;
}
void pop(Tpilha * cabeca, int * pont_diamantes){
    if(cabeca->prox != NULL){
        (*pont_diamantes)++;
        Tpilha * aux;
        aux = cabeca->prox;
        cabeca->prox = aux->prox;
        free(aux);
    }
}
void limpando_pilha(Tpilha * cabeca){
    while(cabeca->prox != NULL){
        Tpilha* aux;
        aux = cabeca->prox;
        cabeca->prox = aux->prox;
        free(aux);
    }
    free(cabeca);
}
int main(){
    int N;
    scanf("%d", &N);


    while(N > 0){
        Tpilha * cabeca;
        cabeca = malloc(sizeof(Tpilha));
        cabeca->prox = NULL;

        //Fazendo a leitura dos casos
        char expressao[101];//Por conta do \0
        scanf("%s", expressao);

        //Fazendo a contagem dos diamantes
        int i;
        i = 0;
        int diamantes = 0;
        int * pont_diamantes = &diamantes;

        while(expressao[i] != '\0'){
            if(expressao[i] == '<'){
                push(cabeca);
            }
            else if(expressao[i] == '>'){
                pop(cabeca, pont_diamantes);
            }
            i++;
        }

        //Resultado
        printf("%d\n", diamantes);

        //Limpando a pilha
        limpando_pilha(cabeca);
        N--;
    }
    return 0;
}