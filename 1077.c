
/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Davi Callegario Caetano
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1077
Data        : 24/09/2026
Objetivo    : Transforma uma expressão infixa em posfixa
Dificuldade : Difícil
Uso de IA   : Ajustes em alguns erros
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

typedef struct no Tpilha;

struct no{
    char valor;
    Tpilha * prox;
};
void push(char operando, Tpilha * cabeca){
    Tpilha * nova;
    nova = malloc(sizeof(Tpilha));
    nova->valor = operando;
    nova->prox = cabeca->prox;
    cabeca->prox = nova;
}
void pop(Tpilha * cabeca){
    Tpilha * aux;
    aux = cabeca->prox;
    cabeca->prox = aux->prox;
    //Para nao imprimir parenteses
    if(aux->valor != '('){
        printf("%c", aux->valor);
    }
    free(aux);
}
//Função para determinar a prioridade dos operadores
int prioridade(char operador){
    if(operador == '+' || operador == '-'){
        return 1;
    }
    else if(operador == '*' || operador == '/'){
        return 2;
    }
    else if(operador == '^'){
        return 3;
    }
    return 0;
}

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
        while(expressao[i] != '\0'){
            //Se for um operando
            if((expressao[i] >= 'A' && expressao[i] <= 'Z') || (expressao[i] >= 'a' && expressao[i] <= 'z') || (expressao[i] >= '0' && expressao[i] <= '9')){
                printf("%c", expressao[i]);
            }
            //Se for um operador
            if(expressao[i] == '+' || expressao[i] == '-' || expressao[i] == '*' || expressao[i] == '/' || expressao[i] == '^'){
                while(cabeca->prox != NULL && prioridade(cabeca->prox->valor) >= prioridade(expressao[i])){
                    pop(cabeca);    
                }
                push(expressao[i], cabeca);
            }
            //Parenteses
            if(expressao[i] == '('){
                push(expressao[i], cabeca);
            }
            if(expressao[i] == ')'){
                while(cabeca->prox != NULL && cabeca->prox->valor != '('){
                    pop(cabeca);
                }
                pop(cabeca); // Tirar o ) que ficou na pilha
            }
            i++;
        }
        //Esvaziando tudo que sobrou
        while(cabeca->prox != NULL){
            pop(cabeca);
        }
        printf("\n");
        casos--;
    }

    return 0;
}