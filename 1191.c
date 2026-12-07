/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Davi Callegario Caetano
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1191
Data        : 25/11/2026
Objetivo    : Reconstruir a árvore, dado o prefixo e o infixo;
Dificuldade : Tranquilo, adaptação do exercício 1194
Uso de IA   : Somente para entender quando finalizar o programa
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

void montando_posfixa(char infixa[], char prefixa[], int * pont_prefixa, int inicio, int fim){
    if(inicio > fim){
        return;
    }
    char raiz;
    int posicao = inicio;
    raiz = prefixa[(*pont_prefixa)];
    (*pont_prefixa)++;
    //Encontrando essa raiz na infixa:
    while(infixa[posicao] != raiz){
        posicao++;
    }
    //Analisando esquerda:
    montando_posfixa(infixa, prefixa, pont_prefixa, inicio, (posicao-1));
    //Analisando direita:
    montando_posfixa(infixa, prefixa, pont_prefixa, (posicao+1), fim);
    printf("%c", raiz);
}
int encontrando_fim(char prefixa[]){
    int i = 0;
    while(prefixa[i] != '\0'){
        i++;
    }
    return (i);
}
int main(){
    char prefixa[27];
    char infixa[27];
    //27 por conta do '\0'

    while(scanf("%s %s", prefixa, infixa) != EOF){
        int n;
        n = encontrando_fim(prefixa);

        //índices para controle
        int inicio, fim, aux_prefixa;
        int * pont_prefixa;
        pont_prefixa = &aux_prefixa;
        aux_prefixa = 0;
        fim = (n-1);
        inicio = 0;
        montando_posfixa(infixa, prefixa, pont_prefixa, inicio, fim);
        printf("\n");
    }
    return 0;
}