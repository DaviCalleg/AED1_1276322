/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Davi Callegario Caetano
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1194
Data        : 25/11/2026
Objetivo    : Encontrar o posfixo, dado o prefixo e o infixo;
Dificuldade : Difícil
Uso de IA   : Ajustar erros de impressão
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

int main(){
    int casos;
    scanf("%d", &casos);

    while(casos > 0){
        int n; //Numero de nodos
        scanf("%d", &n);
        //Leitura:
        char prefixa[n + 1];
        scanf("%s", prefixa);
        char infixa[n + 1];
        scanf("%s", infixa);

        //índices para controle
        int inicio, fim, aux_prefixa;
        int * pont_prefixa;
        pont_prefixa = &aux_prefixa;
        aux_prefixa = 0;
        fim = (n-1);
        inicio = 0;
        montando_posfixa(infixa, prefixa, pont_prefixa, inicio, fim);
        printf("\n");
        casos--;
    }
    return 0;
}