/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Davi Callegario Caetano
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1200
Data        : 25/11/2026
Objetivo    :  Implementação de árvore de busca
Dificuldade :  Média
Uso de IA   :  Ajuste na saída para validação do beecrowd
-------------------------------------------------------------------------- */
#include<stdio.h>
#include<stdlib.h>
#include<string.h> //Biblioteca de string

//Estrutura da arvore
typedef struct no Tno;

struct no{
    Tno* Esq;
    Tno* Dir;
    int valor; //Como é uma árvore de busca, é necessário fazer o casting para inteiro e organizar de acordo com a tabela ASCII
};

void push(Tno* novo, Tno* raiz){
    if(raiz->valor == 0){
        raiz->valor = novo->valor;
        free(novo);
    }
    else{
        if(novo->valor > raiz->valor){
            if(raiz->Dir == NULL){
                raiz->Dir = novo;
            }
            else{
                push(novo, raiz->Dir);
            }
        }
        else if(novo->valor < raiz->valor){
            if(raiz->Esq == NULL){
                raiz->Esq = novo;
            }
            else{
                push(novo, raiz->Esq);
            }
        }
    }
}
void prefixa(Tno* raiz, int * prim){
    if((*prim) == 0){
        printf("%c", raiz->valor);
        (*prim)++;
    }
    else{
        printf(" %c", raiz->valor);
    }
    if(raiz->Esq != NULL){
        prefixa(raiz->Esq, prim);
    }
    if(raiz->Dir != NULL){
        prefixa(raiz->Dir, prim);
        
    }
}
void infixa(Tno*raiz, int * prim){
    if(raiz->Esq != NULL){
        infixa(raiz->Esq, prim);
    }
    if((*prim) == 0){
        printf("%c", raiz->valor);
        (*prim)++;
    }
    else{
        printf(" %c", raiz->valor);
    }
    if(raiz->Dir != NULL){
        infixa(raiz->Dir, prim);
    }
}
void posfixa(Tno*raiz, int * prim){
    if(raiz->Esq != NULL){
        posfixa(raiz->Esq, prim);
    }
    if(raiz->Dir != NULL){
        posfixa(raiz->Dir, prim);
    }
    if((*prim) == 0){
        printf("%c", raiz->valor);
        (*prim)++;
    }
    else{
        printf(" %c", raiz->valor);
    }
}
int busca_binaria(Tno* raiz, int conteudo){
    if(raiz == NULL){
        return 0;
    }
    if(raiz->valor == conteudo){
        return 1;
    }
    if(raiz->valor < conteudo){
        return busca_binaria(raiz->Dir, conteudo);
    }
    if(raiz->valor > conteudo){
        return busca_binaria(raiz->Esq, conteudo);
    }
}
int main(){
    //String para receber o comando
    char comando[10];

    Tno* raiz;
    raiz = malloc(sizeof(Tno));
    raiz->Dir = NULL;
    raiz->Esq = NULL;
    raiz->valor = 0;
    int * primeiro;
    int p_impressao = 0;
    primeiro = &p_impressao;

    //Enquanto scanf ler um conteúdo
    while(scanf("%s",comando) != EOF){
        //identificando o comando
        //Função strcmp utilizada para comparar a string com o comando
        if(strcmp(comando, "I") == 0){
            char conteudo;
            scanf(" %c", &conteudo);
            Tno* novo;
            novo = malloc(sizeof(Tno));
            novo->valor = (int) conteudo;
            novo->Dir = NULL;
            novo->Esq = NULL;
            //Comando para inserir um elemento na árvore
            if(raiz->valor == '0'){
                raiz->valor = (int) conteudo;
            }
            else{
                push(novo, raiz);
            }
        }
        if(strcmp(comando, "INFIXA") == 0){
            p_impressao = 0;
            infixa(raiz, primeiro);
            printf("\n");
        }
        if(strcmp(comando, "PREFIXA") == 0){
            p_impressao = 0;
            prefixa(raiz, primeiro);
            printf("\n");
        }
        if(strcmp(comando, "POSFIXA") == 0){
            p_impressao = 0;
            posfixa(raiz, primeiro);
            printf("\n");
        }
        if(strcmp(comando, "P") == 0){
            int resultado;
            char conteudo;
            scanf(" %c", &conteudo);
            resultado = busca_binaria(raiz, (int) conteudo);
            if(resultado == 1){
                printf("%c existe\n", conteudo);
            }
            else if(resultado == 0){
                printf("%c nao existe\n", conteudo);
            }
        }
    }
    return 0;
}