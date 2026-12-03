/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Davi Callegario Caetano
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1062
Data        : 20/11/2026
Objetivo    : Verificar se é possível organizar uma saída de vagões; 
Uso de IA   : Ajuda em alguns erros cometidos
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

typedef struct vagao Tvagao;

struct vagao{
    int num;
    Tvagao *prox;
};

void push(int num, Tvagao* cabeca){
    Tvagao* novo;
    novo = malloc(sizeof(Tvagao));
    novo->num = num;
    novo->prox = cabeca->prox;
    cabeca->prox = novo;
}

void pop(Tvagao * cabeca){
    Tvagao * aux;
    aux = cabeca->prox;
    cabeca->prox = aux->prox;
    free(aux);
}
int * lendo_permutacao(int qtd_vagoes){
    int * permutacao;
    permutacao = malloc(qtd_vagoes * sizeof(int));
    for(int i = 0; i < qtd_vagoes; i++){
        scanf("%d", &permutacao[i]);
        if(i == 0 && permutacao[i] == 0){
            break;
        }
    }
    return permutacao;
}
void limpar_pilha(Tvagao * cabeca){
    
    while(cabeca->prox != NULL){
        pop(cabeca);
    }
}
int main(){
    Tvagao * cabeca;
    cabeca = malloc(sizeof(Tvagao));
    cabeca->prox = NULL;
    cabeca->num = 0;

    int qtd_vagoes; //Quantidade de vagões;
    scanf("%d", &qtd_vagoes);
    //Lendo ate que a quantidade de vagoes seja zero
    while(qtd_vagoes != 0){
        //Lendo a permutação
        int * permutacao;
        permutacao = lendo_permutacao(qtd_vagoes); //Retorna o endereço do vetor
        while(permutacao[0] != 0){
            int ult_empilhado = 1;
            int verificacao = 0;
            Tvagao * aux;
            for(int j = 0; j < qtd_vagoes; j++){
                //Lembra dos que já foram empilhados
                while(ult_empilhado <= permutacao[j]){
                    push(ult_empilhado , cabeca);
                    ult_empilhado++;
                }   
                //Verificação
                aux = cabeca->prox;
                if(permutacao[j] == aux->num){
                    pop(cabeca);
                }
                else{
                    verificacao = 1;
                    limpar_pilha(cabeca);
                    break;   
                }
            }
            if(verificacao == 1){
                printf("No\n");
            }
            else if(verificacao == 0){
                printf("Yes\n");
            }
            permutacao = lendo_permutacao(qtd_vagoes); //Lendo a permutação novamente
        }
        printf("\n");
        scanf("%d", &qtd_vagoes); //Lendo novamente a quantidade de vagões
    }
    return 0;
}
