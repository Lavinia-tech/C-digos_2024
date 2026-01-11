#include <stdio.h>
#define TAM 10

int lista[TAM], prim, ult;

void listar (int valor)
{
    if(ult==TAM-1)
    {
        printf("Lista cheia\n");
        return;
    }
    if(prim==-1)
    {
        prim=0;
        ult=0;
        lista[prim]=valor;
        return;
    }
    ult=ult+1;
    lista[ult]=valor;
}
int busca(int valor)
{
    int i;
    for(i=0; i<=ult; i++)
    {
        if(lista[i]==valor)
            return i;
    }
    return -1;
}
int remover(int valor)
{
    int posicao, i;
    posicao=busca(valor);
    printf("%d\n", busca(valor));
    i=posicao;
    printf("i=%d\n");
    for(i=posicao; i<ult; i++)
    {
        lista[i]=lista[i+1];
        printf("%d=%d\n", i, i+1);
    }
    printf("ultimo=%d\n", ult);
    ult=ult-1;
    return posicao;
}
void imprimir()
{
    int i;
    if(prim==-1)
    {
        printf("A lista esta vazia!\n");
        return;
    }
    printf("\nLista: \n");
    for(i=0; i<=ult; i++)
    {
        printf(" %d ", lista[i]);
    }
    printf("\n\n");
}
int main()
{
    prim=-1;
    ult=-1;
    int opcao, valor;
    while(opcao!=5)
    {printf("\n\tMENU\n1-Listar\n2-Remover\n3-Busca\n4-Imprimir\n5-Sair\nopcao: ");
    scanf("%d", &opcao);
    switch(opcao)
    {
        case 1: {printf("Qual valor deseja listar? ");
                scanf("%d", &valor);
                listar(valor);
                break;}
        case 2: {printf("Qual valor deseja remover? ");
                 scanf("%d", &valor);
                 if(remover(valor)!=-1)
                    printf("%d removido", valor);
                    else printf("O elemento ja nao existe na lista");
                 break;
        }
        case 3:{printf("Qual valor deseja buscar? ");
                scanf("%d", &valor);
                if(busca(valor)==-1)
                    printf("Este elemento nao existe na lista!\n");
                else printf("%d esta em %d", valor, busca(valor));
                break;}
        case 4: {imprimir();
                break;}

    }
    }
    return 0;
}
