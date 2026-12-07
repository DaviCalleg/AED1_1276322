/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Davi Callegario Caetano
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1201
Data        : 30/11/2026
Objetivo    : Implementação de uma Árvore Binária de Busca
Dificuldade : Complexo por envolver muitas operações com árvore
Uso de IA   : Ajuda na parte de retirar um elemento
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//Estrutura da árvore binária:
typedef struct no Tno;

struct no{
    int valor;
    Tno* Esq;
    Tno* Dir;
};
Tno* inserir(Tno* raiz, int n){
    if(raiz == NULL){
        raiz = malloc(sizeof(Tno));
        raiz->Dir = NULL;
        raiz->Esq = NULL;
        raiz->valor = n;
        return raiz;
    }
    else{
        if(n > raiz->valor){
            if(raiz->Dir == NULL){
                Tno* novo;
                novo = malloc(sizeof(Tno));
                novo->Dir = NULL;
                novo->Esq = NULL;
                novo->valor = n;
                raiz->Dir = novo;
            }
            else{
                inserir(raiz->Dir, n);
            }
        }
        else if(n < raiz->valor){
            if(raiz->Esq == NULL){
                Tno* novo;
                novo = malloc(sizeof(Tno));
                novo->Dir = NULL;
                novo->Esq = NULL;
                novo->valor = n;
                raiz->Esq = novo;
            }
            else{
                inserir(raiz->Esq, n);
            }
        }
        return raiz;
    }
}
void infixa(Tno* raiz, int * primeiro){
    if(raiz == NULL){
        return;
    }
    else{
        //Esquerda
        infixa(raiz->Esq, primeiro);
        if((*primeiro) == 1){
            printf("%d", raiz->valor);
            (*primeiro) = 0;
        }
        else{
            printf(" %d", raiz->valor);
        }
        //Direita
        infixa(raiz->Dir, primeiro); 
    }
}
void prefixa(Tno* raiz, int * primeiro){
    if(raiz == NULL){
        return;
    }
    else{
        if((*primeiro) == 1){
            printf("%d", raiz->valor);
            (*primeiro) = 0;
        }
        else{
            printf(" %d", raiz->valor);
        }
        //Esquerda
        prefixa(raiz->Esq, primeiro);
        //Direita
        prefixa(raiz->Dir, primeiro); 
    }
}
void posfixa(Tno* raiz, int * primeiro ){
    if(raiz == NULL){
        return;
    }
    else{
         //Esquerda
        posfixa(raiz->Esq, primeiro);
        //Direita
        posfixa(raiz->Dir, primeiro); 
        
        if((*primeiro) == 1){
            printf("%d", raiz->valor);
            (*primeiro) = 0;
        }
        else{
            printf(" %d", raiz->valor);
        }
    }
}
int busca(Tno* raiz, int elemento){
    if(raiz == NULL){
        return 0;
    }
    if(raiz->valor == elemento){
        return 1;
    }
    if(elemento > raiz->valor){
        return busca(raiz->Dir, elemento);
    }
    if(elemento < raiz->valor){
        return busca(raiz->Esq, elemento);
    }
}

Tno* retirar(Tno* raiz, int elemento){
    if(raiz == NULL){
        return NULL;
    }
    //Encontrando a posição do elemento
    if(elemento > raiz->valor){
        raiz->Dir = retirar(raiz->Dir, elemento);
    }
    else if(elemento < raiz->valor){
        raiz->Esq = retirar(raiz->Esq, elemento);
    }
    else{
        // Casos possíveis
        //Sem filhos
        if(raiz->Esq == NULL && raiz->Dir == NULL){
            free(raiz);
            return NULL;
        }
        //Somente um filho
        if(raiz->Esq == NULL || raiz->Dir == NULL){
            Tno* aux;
            if(raiz->Esq != NULL){
                aux = raiz->Esq; 
            }
            else if(raiz->Dir != NULL){
                aux = raiz->Dir; 
            }
            free(raiz);
            return aux;
        }
        //Com dois filhos
        if(raiz->Esq != NULL && raiz->Dir != NULL){
            //Encontrando maior da esquerda:
            Tno * aux;
            aux = raiz->Esq;
            while(aux->Dir != NULL){
                aux = aux->Dir;
            }

            //Trocando valor com o que queremos remover
            raiz->valor = aux->valor;

            raiz->Esq = retirar(raiz->Esq,  aux->valor);
        }
    }
    return raiz;
}
int main(){

    //Construindo a árvore:
    Tno * raiz = NULL;
    int contagem = 1;
    int *primeiro = &contagem;
    //Operações
    char expressao[10];
    while(scanf("%s", expressao) != EOF){

       if(strcmp(expressao, "I") == 0){
            int elemento;
            scanf(" %d", &elemento);
            raiz = inserir(raiz, elemento);
       }
       if(strcmp(expressao, "INFIXA") == 0){
            contagem = 1;
            infixa(raiz, primeiro);
            printf("\n");
       }
       if(strcmp(expressao, "PREFIXA") == 0){
            contagem = 1;
            prefixa(raiz, primeiro);
            printf("\n");
       }
       if(strcmp(expressao, "POSFIXA") == 0){
            contagem = 1;
            posfixa(raiz, primeiro);
            printf("\n");
       }
       if(strcmp(expressao, "P") == 0){
            int elemento;
            scanf(" %d", &elemento);
            int resposta;
            resposta = busca(raiz, elemento);
            if(resposta == 0){
                printf("%d nao existe\n", elemento);
            }
            else if(resposta == 1){
                printf("%d existe\n", elemento);
            }
       }
       if(strcmp(expressao, "R") == 0){
            int elemento;
            scanf(" %d", &elemento);
            raiz = retirar(raiz, elemento);
       }
    }

    return 0;
}