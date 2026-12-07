/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Davi Callegario Caetano
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1082
Data        : 10/11/2026
Objetivo    : Análise de Grafos
Dificuldade : Média alta
Uso de IA   : Concertar detalhes (Impressão em ordem alfabética...)
-------------------------------------------------------------------------- */
#include<stdio.h>
#include<stdlib.h>

//Implementando o grafo pelo método de matriz de adjacência
int ** implementando_grafo(int Vertices){
    int ** grafo;
    grafo = malloc(Vertices * sizeof(int*));
    
    for(int i = 0;i < Vertices;i++){
        grafo[i] = malloc(Vertices * sizeof(int));
    }

    //Atribuindo o valor zero a cada posição
    for(int j = 0; j < Vertices; j++){
        for(int k = 0; k < Vertices; k++){
            grafo[j][k] = 0;
        }
    }

    return grafo;
}
void limpeza_grafo(int ** grafo, int Vertices){

    for(int i=0;i < Vertices; i++){
        free(grafo[i]);
    }

    free(grafo);

}
void dfs(int vertice, int visitado[], int** grafo, int V, int print_letras[]){
    //Marcando para imprimir
    print_letras[vertice] = 1;
    //Verificando se ja foi visitado
    if(visitado[vertice] == 1){
        return;
    }
    else{
        //Marcar ele como visitado
        visitado[vertice] = 1;
        //Olhando para os vizinhos
        for(int i = 0;i < V;i++){
            if((grafo[vertice][i]) == 1){
                dfs(i, visitado, grafo, V, print_letras);
            }
        }
    }
}
int main(){
    int casos, contagem = 1;
    scanf("%d", &casos); 

    while (casos > 0){
        int V, E;
        scanf("%d %d", &V, &E);
        char vertice1, vertice2;
        int ** grafo;
        grafo = implementando_grafo(V);
        for(int i = 0; i < E;i++){
            scanf(" %c %c", &vertice1, &vertice2); //Lendo as ligações
            grafo[((int) vertice1) - 97][((int) vertice2) - 97] = 1; //Nessa etapa é necessário fazer um casting considerando os valores na tabela ASCII
            grafo[((int) vertice2) - 97][((int) vertice1) - 97] = 1; //Grafo não direcionado
        }
    
        //Saída
        printf("Case #%d:\n", contagem);
        
        //Aplicando o DFS para contar os casos
        //Vetor de visitados
        int visitado[V];
        for(int l = 0; l < V; l++){
            visitado[l] = 0;
        }

        //Vetor para imprimir os vértices de cada componente
        int print_letras[V];
        for(int n = 0; n < V; n++){
            print_letras[n] = 0;
        }
        int indice = 0;
        int *aux = &indice;
        
        //Primeiro vértice a ser visitado
        int vertice = 0;
        int componentes = 0;

        //Olhando todos os vértices do grafo
        for(int m = 0; m < V; m++){
            if(visitado[m] == 0){
    
                dfs(m, visitado, grafo, V, print_letras);

                //Imprimindo vertices em ordem
                for(int n = 0; n < V; n++){
                    if(print_letras[n] == 1){
                        printf("%c,", (char) (97 + n));
                    }
                    print_letras[n] = 0;
                }

                componentes++;
                printf("\n");
            }
        }
        printf("%d connected components", componentes);
        limpeza_grafo(grafo, V);
        casos--;
        contagem++;
        printf("\n\n");
    }
    return 0;
}