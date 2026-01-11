#include <stdio.h>
#define TAM 10

int pilha[TAM];
int topo;

void push(int n)
{
    if(topo==TAM-1)
        printf("Pilha cheia!\n");
    else {topo=topo+1;
    pilha[topo]=n;
    printf("pilha[%d]=%d\n", topo, n);}
}
int pop()
{
    if(topo==-1)
    {
        printf("Pilha vazia!\n\n");
        return -1;
    }
    else return pilha[topo];
}
void imprimir()
{
    int i;
    if(topo==-1)
    {
        printf ("Pilha vazia!");
        return;
    }
    printf("PILHA: \n");
    for(i=0; i<topo+1; i++)
        printf("pilha[%d]= %d\n", i, pilha[i]);
}
int main()
{
    topo=-1;
    int opcao, n;
    while(opcao!=4)
    {printf("\tMENU\n1-Empilhar\n2-Desempilhar\n3-Imprimir\n4-Sair\nopcao: ");
    scanf("%d", &opcao);
    switch(opcao)
    {
        case 1: {printf("Numero que deseja inserir: ");
                scanf("%d", &n);
                push(n);
                break;}
        case 2: {if(pop()!=-1)
                {
                    printf("pop()=>%d\n", pop());
                    topo=topo-1;
                    break;
                }
        }
        case 3: {imprimir();
                break;}
    }
    }
    return 0;
}
