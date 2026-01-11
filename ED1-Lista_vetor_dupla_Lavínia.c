#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

#define SIZE 8
#define NULL_INDEX -1

// Estrutura que representa um nó da lista duplamente encadeada
typedef struct {
    int dado;
    int prox; // Índice do próximo nó
    int ant; // Índice do nó anterior
} Node;

// Vetor estático que armazena os nós
Node list[SIZE];
// Ponteiro para o início da lista encadeada (índice do primeiro elemento)
int prim;
// Ponteiro para o início da lista livre (índice da primeira posição disponível)
int freeList;

// Inicializa o vetor: define a lista livre e marca a lista principal como vazia
void initList() {
    int i;
    prim = NULL_INDEX;
    freeList = 0;
    // Inicializa a lista livre: cada posição aponta para a próxima
    for (i = 0; i < SIZE - 1; i++) {
        list[i].prox = i + 1;
        list[i].ant  = NULL_INDEX; // Não utilizado na lista livre
    }
    list[SIZE - 1].prox = NULL_INDEX;
    list[SIZE - 1].ant = NULL_INDEX;
}

// Aloca um novo nó da lista livre
// Retorna o índice do nó alocado ou -1 se não houver espaço
int allocateNode() {
    if( freeList == NULL_INDEX ) {
        return NULL_INDEX; // Sem espaço disponível
    }
    int novoReg = freeList;
    freeList = list[ freeList ].prox;
    // Limpa os ponteiros do novo nó
    list[novoReg].prox = NULL_INDEX;
    list[novoReg].ant = NULL_INDEX;
    return novoReg;
}

// Libera um nó, adicionando-o de volta à lista livre
void freeNode(int index) {
    list[index].prox = freeList;
    list[index].ant = NULL_INDEX; // Opcional
    freeList = index;
}

// Insere um novo valor de forma ordenada (ordem crescente) na lista duplamente encadeada
void insertOrdered(int value) {
    int novoReg = allocateNode();
    if (novoReg == NULL_INDEX) {
        printf("Erro: Lista cheia, nao foi possivel inserir o valor %d.\n\n", value);
        return;
    }
    list[novoReg].dado = value;
    // Se a lista estiver vazia, insere o primeiro nó
    if (prim == NULL_INDEX) {
        prim = novoReg;
        list[ novoReg ].prox = NULL_INDEX;
        list[ novoReg ].ant = NULL_INDEX;
        return;
    }
    // Se o novo valor deve ficar na cabeça (menor que o primeiro)
    if (list[prim].dado >= value) {
        list[novoReg].prox = prim;
        list[novoReg].ant = NULL_INDEX;
        list[prim].ant = novoReg;
        prim = novoReg;
        return;
    }
    // Procura a posição correta para inserção
    int atual = prim;
    while( list[ atual ].prox != NULL_INDEX &&
	           list[ list[ atual ].prox ].dado < value) {
        atual = list[ atual ].prox;
    }
    // Insere o novo nó após o nó 'atual'
    int proxNode = list[ atual ].prox;
    list[ novoReg ].prox = proxNode;
    list[ novoReg ].ant = atual;
    list[ atual ].prox = novoReg;
    // Se houver um nó depois, atualiza seu ponteiro ant
    if (proxNode != NULL_INDEX) {
        list[proxNode].ant = novoReg;
    }
}

// Exibe os elementos da lista (ordem crescente)
void displayList() {
    int atual = prim;
    printf("Lista duplamente encadeada (ordenada): ");
    while (atual != NULL_INDEX) {
        printf("\n%d ", list[atual].dado);
        atual = list[atual].prox;
    }
    printf("\n");
}
int busca(int valor)
{
    int i, atual=-1;
    for(i=0; i<SIZE; i++)
    {
        if(list[i].dado==valor && list[i].dado!=NULL_INDEX)
            atual=i;
    }
    return atual;
}

void remover(int valor)
{
    int i, atual;
    atual=-1;
    if (prim == NULL_INDEX)
    {
        printf ("A lista já está vazia, não há o que remover!\n\n");
        return;
    }
    atual=busca(valor);
    if(atual==-1)
    {
        printf("Este elemento não existe!\n\n");
        return;
    }
    if(atual==prim)
    {
        int temp=prim;
        prim = list[prim].prox;

        if (prim != NULL_INDEX)
            list[prim].ant=NULL_INDEX;

        freeNode(temp);
        return;
    }
    else{
        int temp=atual;
        list[ list[atual].ant ].prox = list[atual].prox;
        list[ list[atual].prox ].ant = list[atual].ant;
        freeNode(temp);
    }
}
int main() {
    int valor;
	setlocale(LC_ALL, "Portuguese");
    initList();
    // Exemplos de inserção (a ordem de inserção não importa, pois a inserção é ordenada)
    insertOrdered(30);
    insertOrdered(10);
    insertOrdered(20);
    insertOrdered(5);
    insertOrdered(25);
    insertOrdered(40);
    insertOrdered(15);
    insertOrdered(3);
    insertOrdered(22);

    displayList();

    printf("Qual valor deseja localizar? ");
    scanf("%d", &valor);
    printf("%d\n", busca(valor));

    printf("Qual valor deseja remover? ");
    scanf("%d", &valor);
    remover(valor);

    displayList();

    insertOrdered(22);
    displayList();
    return 0;
}
