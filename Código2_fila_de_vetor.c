#include <stdio.h>
#define TAM 10

int fila[TAM], prim, ult;

void enqueue (int valor)
{
    if(ult==TAM-1)
    {
        printf("Fila cheia\n");
        return;
    }
    if(prim==-1)
    {
        prim=0;
        ult=0;
        fila[prim]=valor;
        return;
    }
    ult=ult+1;
    fila[ult]=valor;
}
int dequeue()
{
    if(prim==-1)
    {
        return -1;
    }
    int aux, i;
    aux=fila[0];
    for(i=0; i<=ult; i++)
    {
        fila[i]=fila[i+1];
    }
    ult=ult-1;
    return aux;
}
void imprimir()
{
    int i;
    if(prim==-1)
    {
        printf("A fila esta vazia!\n");
        return;
    }
    printf("\nFila: \n");
    for(i=0; i<=ult; i++)
    {
        printf(" %d ", fila[i]);
    }
    printf("\n\n");
}
int main()
{
    prim=-1;
    ult=-1;
    int opcao, valor;
    while(opcao!=4)
    {printf("\tMENU\n1-Enfileirar\n2-Desenfileirar\n3-Imprimir\n4-Sair\nopcao: ");
    scanf("%d", &opcao);
    switch(opcao)
    {
        case 1: {printf("Qual valor deseja enfileirar? ");
                scanf("%d", &valor);
                enqueue(valor);
                break;}
        case 2: {printf("%d saiu da fila\n", dequeue());
                break;
        }
        case 3: {imprimir();
                break;}
    }
    }
    return 0;
}
