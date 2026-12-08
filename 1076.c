/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Davi Callegario Caetano
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1076
Data        : 24/09/2026
Objetivo    : Labirinto com Grafos
Dificuldade : Média
Uso de IA   : Conseguir compreender melhor o problema
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>
int ** implementando_grafo(int V){
    int ** grafo;
    grafo = malloc(V * sizeof(int *));

    for(int i = 0; i < V; i++){
        grafo[i] = malloc(V * sizeof(int));
    }

    //Atribuindo zero
    for(int l = 0; l < V; l++){
        for(int m = 0; m < V; m++){
            grafo[l][m] = 0;
        }
    }
    return grafo;
}
void dfs(int ** grafo, int origem, int visitado[], int V, int * pont_qtd_mov){
        //Marcando como visitado
        visitado[origem] = 1;

        //Olhando para seus vizinhos
        for(int i = 0; i < V; i++){
            if(grafo[origem][i] == 1 && visitado[i] == 0){
                //Contabilizando passos
                (*pont_qtd_mov) += 2;
                dfs(grafo, i, visitado, V, pont_qtd_mov);
            }
        }
}
void limpando_grafo(int ** grafo, int V){

    for(int i = 0;i < V;i++){
        free(grafo[i]);
    }

    free(grafo);
}
int main(){
    int T;
    scanf("%d", &T);

    while(T > 0){
        int N, V, A; 
        scanf("%d", &N);//Local de inicio e fim;
        scanf("%d", &V); //Quantidade de Vértice;
        scanf("%d", &A); //Quantidade de Arestas;

        int ** grafo;
        grafo = implementando_grafo(V);

        //Conexões:
        int vertice1, vertice2;
        for(int i = 0; i < A; i++){
            scanf(" %d %d", &vertice1, &vertice2);
            grafo[vertice1][vertice2] = 1;
            grafo[vertice2][vertice1] = 1;
        }

        //Fazendo DFS a partir de N;
        int visitado[V];
        //Zerando as posições
        for(int i = 0; i < V;i++){
            visitado[i] = 0;
        }
        int origem = N, qtd_movimentos = 0;
        int * pont_qtd_mov = &qtd_movimentos;

        dfs(grafo, origem, visitado, V, pont_qtd_mov);
        
        printf("%d\n", qtd_movimentos);
        limpando_grafo(grafo, V);
        T--;
    }
    return 0;
}