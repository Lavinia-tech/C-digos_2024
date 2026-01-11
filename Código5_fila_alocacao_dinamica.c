#include <stdio.h>
#include <stdlib.h>

typedef struct ELEMENTO{
    int dado;
    struct ELEMENTO *prox;
}ELEMENTO;

typedef struct FILAA{
    ELEMENTO *prim;
    ELEMENTO *ult;
}FILA;

void enfileirar(int valor, FILA *f)
{
    ELEMENTO *x=(ELEMENTO*)malloc(sizeof(ELEMENTO));
    if(x==NULL)
    {
        printf("Erro na alocacao do elemento!\n");
        return;
    }
    else
        {
        x->dado=valor;
        x->prox=NULL;
        if(f->prim==NULL)
           f->prim=x;
        else f->ult->prox=x;
        f->ult=x;
        printf("enfileirando %d\n", valor);
        }

}
int desenfileirar(FILA *f)
{
    ELEMENTO *x=f->prim;
    int dado;
    if(x!=NULL)
    {
        f->prim=x->prox;
        x->prox=NULL;
        dado=x->dado;
        free(x);
        if(f->prim==NULL)
            f->ult=NULL;
        return dado;
    }
    else{printf("Fila vazia!\n");
        return -1;
    }
}
void imprimir(FILA *f)
{
    ELEMENTO *x=f->prim;
    if(x!=NULL)
    {
        printf("Fila: \n");
        while(x!=NULL)
        {
            printf("%d ", x->dado);
            x=x->prox;
        }
        printf("\n");
    }
    else {
        printf("Fila vazia!\n");
        return;
    }
}

int main()
{
    int opcao, n;
    opcao=0;
    FILA *f=(FILA*)malloc(sizeof(FILA));
    if(f==NULL)
        printf("Erro na alocacao!\n");
    else
    {
    f->prim=NULL;
    f->ult=NULL;
    while(opcao!=4)
    {
    printf("\tMENU\n1-Enfileirar\n2-Desenfileirar\n3-Imprimir\n4-Sair\nopcao: ");
    scanf("%d", &opcao);
    switch(opcao)
    {
        case 1: {printf("Numero que deseja enfileirar: ");
                scanf("%d", &n);
                enfileirar(n, f);
                break;}
        case 2: {
                    printf("elemento retirado da fila: %d\n", desenfileirar(f));
                    break;
                }
        case 3: {imprimir(f);
                break;}
        }
    }
    }
    return 0;
}
