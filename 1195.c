/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Davi Callegario Caetano
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1195
Data        : 25/11/2026
Objetivo    : Contruir uma Árvore Binária de Busca
Dificuldade : Médio
Uso de IA   : Findar conceitos de árvore binária
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

//Estrutura da árvore binária:
typedef struct no Tno;

struct no{
    int valor;
    Tno* Esq;
    Tno* Dir;
};

void push(Tno * novo, Tno * raiz){
    if(novo->valor > raiz->valor){
        if(raiz->Dir == NULL){
            raiz->Dir = novo;
        }
        else if(raiz->Dir != NULL){
            push(novo, raiz->Dir);
        }
    }
    else if(novo->valor < raiz->valor){
        if(raiz->Esq == NULL){
            raiz->Esq = novo;
        }
        else if(raiz->Esq != NULL){
            push(novo, raiz->Esq);
        }
    }
}

void prefixo(Tno* raiz){
    printf(" %d", raiz->valor);
    if(raiz->Esq != NULL){
        prefixo(raiz->Esq);
    }
    if(raiz->Dir != NULL){
        prefixo(raiz->Dir);
    }
}
void infixo(Tno* raiz){
    if(raiz->Esq != NULL){
        infixo(raiz->Esq);
    }
    printf(" %d", raiz->valor);
    if(raiz->Dir != NULL){
        infixo(raiz->Dir);
    }
}
void posfixo(Tno* raiz){
    if(raiz->Esq != NULL){
        posfixo(raiz->Esq);
    }
    if(raiz->Dir != NULL){
        posfixo(raiz->Dir);
    }
    printf(" %d", raiz->valor);
}

int main(){
    int casos;
    scanf("%d", &casos);
    int contador_casos = 1;

    //Atendendo a exigência de casos máximos e finalizando quando casos chega a 0
    while(casos > 0){
        int N; //Quantidade de números que vão compor a árvore
        scanf("%d", &N);
        if(N > 0 && N <= 500){
            int vet[N]; //Vetor com os números que entraram na árvore
            for(int i = 0; i < N; i++){
                scanf("%d", &vet[i]);
            }
            //Construindo a árvore:
            Tno * raiz;
            raiz = malloc(sizeof(Tno));
            raiz->Esq = NULL;
            raiz->Dir = NULL;
            for(int j = 0; j < N; j++){
                //Primeiro caso
                if(j == 0){
                    raiz->valor = vet[j];
                }
                else{
                    Tno * novo;
                    novo = malloc(sizeof(Tno));
                    novo->valor = vet[j];
                    novo->Esq = NULL;
                    novo->Dir = NULL;
                    push(novo, raiz);
                }
                
            }
            //Casos contagem
            printf("Case %d:\n", contador_casos);
            contador_casos++;

            //Prefixo;
            //Raiz, Esq, Dir...
            printf("Pre.:");
            prefixo(raiz);
            printf("\n");
            //Infixo:
            //Esq, Raiz, Dir
            printf("In..:");
            infixo(raiz);
            printf("\n");
            //Infixo:
            //Esq, Raiz, Dir
            printf("Post:");
            posfixo(raiz);
            printf("\n\n");
        }
        casos--;
    }
    return 0;
}