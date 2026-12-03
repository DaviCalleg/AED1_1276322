#include <stdio.h>
#include <stdlib.h>
/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Davi Callegario Caetano
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1077
Data        : 24/09/2026
Objetivo    : Transforma uma expressão infixa em posfixa
Dificuldade : 
Uso de IA   : 
-------------------------------------------------------------------------- */
typedef struct no Tpilha;

struct no{
    char valor;
    Tpilha * prox;
};
void push
int main(){

    int casos;
    scanf("%d", &casos);

    Tpilha * cabeca = malloc(sizeof(Tpilha));
    cabeca->prox = NULL;

    
    while(casos != 0){
        //Leitura das expressões
        char expressao[300];
        scanf("%s", expressao);
        
        int i = 0;
        while(expressao[0] != '\0'){
            //Se for um operando
            if((expressao[i] <= 'A' && expressao[i] >= 'Z') || (expressao[i] <= 'a' && expressao[i] >= 'z') || (expressao[i] <= '0' && expressao[i] >= '9')){
                push
            }
            //Se for um operador
            if(expressao[i] == '+' || expressao[i] == '-' || expressao[i] == '*' || expressao[i] == '/' || expressao[i] == '^'){
                pop
            }
            //Parentese
            if(expressao[i] == '('){
                push
            }
            if(expressao[i] == ')'){
                pop
            }


        }


    }

    return 0;
}