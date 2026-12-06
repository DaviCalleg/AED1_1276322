/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Davi Callegario Caetano
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1466
Data        : 25/11/2026
Objetivo    : Percurso em árore por nível (Impressão de árvore usando BFS)
Dificuldade : Médio
Uso de IA   : Sem uso de IA!!!!
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

//Estrutura árvore
typedef struct no Tno;

struct no{
    int num;
    Tno* esq;
    Tno* dir;
};

//Estrutura de lista para BFS

typedef struct lista Tlista;

struct lista{
    int num;
    Tlista * prox;
    Tno* end_arv; //Guardando o endereço da subárvore com aquela raiz
};


void inserindo_num(Tno* raiz, int num){
    if(raiz->num == -1){
        raiz->num = num; 
    }
    else{
        if(raiz->num < num){
            if(raiz->dir == NULL){
                Tno* novo;
                novo = malloc(sizeof(Tno));
                novo->dir = NULL;
                novo->esq = NULL;
                novo->num = num;
                raiz->dir = novo;    
            }
            else{
                inserindo_num(raiz->dir, num);    
            }
        }
        else if(raiz->num > num){
            if(raiz->esq == NULL){
                Tno* novo;
                novo = malloc(sizeof(Tno));
                novo->dir = NULL;
                novo->esq = NULL;
                novo->num = num;
                raiz->esq = novo;    
            }
            else{
                inserindo_num(raiz->esq, num);    
            }
        }
    }
}
void push(Tlista* cabeca, int num,  Tno* raiz){
    Tlista* novo;
    novo = malloc(sizeof(Tlista));
    novo->num = num;
    novo->prox = NULL;
    novo->end_arv = raiz;
    //Adicionando no final da fila
    Tlista * aux;
    aux = cabeca;
    while(aux->prox != NULL){
        aux = aux->prox;
    }
    aux->prox = novo;
}
void saida_bfs(Tno* raiz, Tlista* cabeca,   int espaco){
    //Busca em largura
    if(espaco == 0){
        printf("%d", raiz->num);  
    }
    else{
        printf(" %d", raiz->num);    
    }  
    //identificando vizinhos
    if(raiz->esq != NULL){
        push(cabeca, raiz->esq->num, raiz->esq); //Salvando elemento na lista para visitar (como são elementos distintos não preciso conferir)
    }
    if(raiz->dir != NULL){
        push(cabeca, raiz->dir->num, raiz->dir); //Salvando elemento na lista para visitar (como são elementos distintos não preciso conferir)
    }
}
void pop(Tlista* cabeca){
    Tlista * aux;
    aux = cabeca->prox;
    cabeca->prox = aux->prox;
    free(aux);
}
void limpando_arvore(Tno * raiz){
    if(raiz == NULL){
        return;
    }
    else{
        if(raiz->dir != NULL){
            limpando_arvore(raiz->dir);
        }
        if(raiz->esq != NULL){
            limpando_arvore(raiz->esq);
        }
    }
    free(raiz);
}
int main(){
    int casos, contagem = 1;
    scanf("%d", &casos);

    while(casos > 0){
        int n; //Quantidade de números
        scanf("%d", &n);

        //Alocando estrutura inicial da árvore
        Tno* raiz;
        raiz = malloc(sizeof(Tno));
        raiz->dir = NULL;
        raiz->esq = NULL;
        raiz->num = -1;

        int num; //variável auxiliar para preencher número;
        for(int i = 0; i < n;i++){
            scanf("%d", &num);
            inserindo_num(raiz, num);
        }

        //Saída
        printf("Case %d:\n", contagem);

        //Criando estrutura de lista para auxiliar
        Tlista * cabeca;
        cabeca = malloc(sizeof(Tlista));
        cabeca->prox = NULL;

        //Colocando a raiz como primeiro número na lista
        push(cabeca, raiz->num, raiz);
        
        //Enquanto a lista não estiver vazia
        //Variável auxiliar para espaço
        int espaco;
        espaco = 0;
        while(cabeca->prox != NULL){
            saida_bfs(cabeca->prox->end_arv, cabeca, espaco);
            pop(cabeca);
            espaco++;
        }
        printf("\n\n");
        contagem++;
        casos--;
        free(cabeca);
        limpando_arvore(raiz);
    }
    return 0;
}