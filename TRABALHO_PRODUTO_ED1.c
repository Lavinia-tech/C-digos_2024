#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <time.h>

#ifndef QUANT
	#define QUANT 1000
#endif

typedef struct {
    int dia, mes, ano, codigo, data;
    char nome[50];
    float preco, num;
    int prox; // Índice do próximo nó
    int ant; // Índice do nó anterior
} Node;

Node list[QUANT];


void inicializarLista(int quant)
{
    int cont;
    list[0].ant=-1;
    list[0].prox=1;
    for(cont=1; cont<quant-1; cont++)
    {
        list[cont].ant=cont-1;
        list[cont].prox=cont+1;
    }
    list[quant-1].ant=quant-2;
    list[quant-1].prox=-1;
}


void main(int argc, char *argv[])
{
	FILE *i, *o;
	int j =0;
	char prod[150][50], d[ 6 ];
	float v;
	int cod = 1, iprod=0, cont = 0, quant = QUANT;
	char linha[ 200 ];
	int prim, ult;

	if( (i = fopen( "nome_produtos.txt", "r") ) == NULL )
		perror("ERRO abertura entrada\n");
	if( (o = fopen( "venda_produtos.txt", "w")) == NULL )
		perror( "ERRO abertura saida\n");
	while( ! feof( i ) ) {
		fgets( prod[ iprod ], sizeof(prod), i );
		prod[ iprod ][ strlen(prod[ iprod ])-1 ] = 0;
		printf( "%s\r ", prod[ iprod ] );
		iprod++;
	}
	fclose( i );
	srand( time( NULL ) );
	if( argc > 1 )
		quant = atoi( argv[ 1 ] );
    prim=0;
    //inicializarLista(quant);
    cont=0;
	while( cont < quant ) {
		cod = rand()%iprod;

		list[cont].mes=rand()%12+1;
		list[cont].ano=rand()%5+2020;

		if(list[cont].mes==2)
        {
            if(list[cont].ano%4==0)
                list[cont].dia=rand()%29+1;
            else list[cont].dia=rand()%28+1;
        }
        else if(list[cont].mes==4 || list[cont].mes==6 || list[cont].mes==9 || list[cont].mes==11)
            list[cont].dia=rand()%30+1;
            else list[cont].dia=rand()%31+1;

		list[cont].codigo=cod;
		strcpy(list[cont].nome, prod[cod]);
		list[cont].num = rand()%999/100.0+1;
		list[cont].preco=rand()%9999/100.0;
		list[cont].data= list[cont].ano*10000+list[cont].mes*100+list[cont].dia;

		sprintf( linha, "%02d/%02d/%04d; %3d; %s; %6.0f; %6.2f\n", list[cont].dia, list[cont].mes,
		            list[cont].ano, list[cont].codigo, list[cont].nome, list[cont].num, list[cont].preco );
		printf( "%s\r ", linha );
		printf("data%d: %d\n", cont, list[cont].data);
		fprintf(o, linha );
		//printf("anterior: %d; proximo: %d\n", list[cont].ant, list[cont].prox);

		cont++;
	}
	fclose( i );
	fclose( o );
}
