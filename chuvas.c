#include <stdio.h>
#include <stdlib.h> // Para atoi e atof
#include <string.h> // Para strtok e strcpy

// 1. Definindo a struct para representar uma linha de dados de chuva
typedef struct {
    char estacao[50]; // Nome da estação de água
    int ano;
    int chuvasMes[12]; // Array para guardar os 12 meses de chuva
} DadosChuva;

typedef struct{
    int ano;
    float chuva;
} AnosChuva;


int bocaina=0, uvaia=0, itaiacoca=0;

#define TAM_LINHA 512    // Tamanho máximo da linha do arquivo
#define MAX_REGISTROS 100 // Número máximo de registros que o array pode armazenar

void media_mes(registros)
{
    int i, j;

}

int main() {
    FILE *arquivo;
    int i, j;
    char linha[TAM_LINHA];
    DadosChuva registros[MAX_REGISTROS]; // Array de structs para armazenar os dados
    AnosChuva BOCAINA[25], ITAIACOCA[25], UVAIA[16];
    int contador_registros = 0;          // Contador de registros lidos

    // Abre o arquivo (ajuste o nome do arquivo se necessário)
    // Se você salvou os dados em 'meus_dados_chuva.txt', use esse nome.
    arquivo = fopen("chuvasEstrutura.csv", "r");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo. Certifique-se de que 'chuvasEstrutura.csv' está na mesma pasta do executável.\n");
        return 1;
    }

    printf("Lendo e armazenando os dados...\n");

    // Lê linha por linha
    while (fgets(linha, sizeof(linha), arquivo) != NULL && contador_registros < MAX_REGISTROS) {
        // Remove o caractere de nova linha (se presente)
        linha[strcspn(linha, "\n")] = 0;
        //printf("%s \n", linha);

        // Verifica se a linha não está vazia
        if (strlen(linha) == 0) {
            continue;
        }

        // --- Parsing da linha e armazenamento na struct ---

        // 1. Estação
        char *token = strtok(linha, ";"); // Usamos ; como delimitador
        if (token != NULL) {
            strncpy(registros[contador_registros].estacao, token, sizeof(registros[contador_registros].estacao) - 1);
            registros[contador_registros].estacao[sizeof(registros[contador_registros].estacao) - 1] = '\0'; // Garante null-termination
        } else {
            // Se não encontrou a estação, pula esta linha ou trata o erro
            continue;
        }
        if(strcmp(registros[contador_registros].estacao, "BOCAINA")==0)
            bocaina++;
        else if(strcmp(registros[contador_registros].estacao, "ITAIACOCA")==0)
            itaiacoca++;
        else if (strcmp(registros[contador_registros].estacao, "UVAIA")==0)
            uvaia++;

        // 2. Ano
        token = strtok(NULL, ";");
        if (token != NULL) {
            registros[contador_registros].ano = atoi(token);
        } else {
            continue;
        }

        // 3. Chuvas por Mês (Janeiro a Dezembro)
        for (i = 0; i < 12; i++) {
            token = strtok(NULL, ";");
            if (token != NULL) {
                // Lida com o caractere '-' que representa dados ausentes
                if (strcmp(token, "-") == 0) {
                    registros[contador_registros].chuvasMes[i] = 0; // Ou outro valor para indicar ausência
                } else {
                    registros[contador_registros].chuvasMes[i] = atoi(token);
                }
            } else {
                // Se faltarem dados de meses, preenche o restante com -1 ou 0
                for (j = i; j < 12; j++) {
                    registros[contador_registros].chuvasMes[j] = 0;
                }
                break; // Sai do loop dos meses
            }
        }

        contador_registros++; // Incrementa o contador de registros lidos
    }

    fclose(arquivo);

    // --- Exemplo de como acessar e imprimir os dados armazenados ---
    //printf("\nDados carregados nas structs:\n");
    for (i = 0; i < contador_registros; i++) {
        //printf("Estacao: %s, Ano: %d, Chuvas: "
        //       registros[i].estacao, registros[i].ano);
        for (j = 0; j < 12; j++) {
            if (registros[i].chuvasMes[j] == -1) {
                //printf("- "); // Imprime '-' para dados ausentes
            } else {
                //printf("%d ", registros[i].chuvasMes[j]);
            }
        }
        //printf("\n");
    }
    itaiacoca=itaiacoca+bocaina;
    uvaia=itaiacoca+uvaia;
    //printf("bocaina: %d, itaiacoca: %d, uvaia: %d\n", bocaina, itaiacoca, uvaia);

    float soma1[12], soma2[12], soma3[12];
    int minimo1=0, minimo2=0, minimo3=0, maximo1=0, maximo2=0, maximo3=0;
    for(i=0; i<12; i++)
    {
        soma1[i]=0;
        soma2[i]=0;
        soma3[i]=0;
    }
    for(i=0; i<12; i++)
    {
        for(j=0; j<bocaina; j++)
        {
            soma1[i]=soma1[i]+registros[j].chuvasMes[i];
            if(registros[j].chuvasMes[minimo1]<registros[j].chuvasMes[i])
                minimo1=i;
            if(registros[j].chuvasMes[maximo1]<registros[j].chuvasMes[i])
                maximo1=i;
        }
        for(j=bocaina; j<itaiacoca; j++)
        {
            soma2[i]=soma2[i]+registros[j].chuvasMes[i];
            if(registros[j].chuvasMes[minimo1]>registros[j].chuvasMes[i])
                minimo2=i;
            if(registros[j].chuvasMes[maximo1]>registros[j].chuvasMes[i])
                maximo2=i;
        }
        for(j=itaiacoca; j<uvaia; j++)
        {
            soma3[i]=soma3[i]+registros[j].chuvasMes[i];
            if(registros[j].chuvasMes[minimo1]<registros[j].chuvasMes[i])
                minimo3=i;
            if(registros[j].chuvasMes[maximo1]<registros[j].chuvasMes[i])
                maximo3=i;
        }
    }
    for(j=0; j<bocaina; j++)
    {
        BOCAINA[j].chuva=0;
        ITAIACOCA[j].chuva=0;
    }
    for(j=0; j<16; j++)
    {
        UVAIA[j].chuva=0;
    }
    for(j=0; j<25; j++)
    {
        BOCAINA[j].ano=registros[j].ano;
        for(i=0; i<12; i++)
        {
            BOCAINA[j].chuva=BOCAINA[j].chuva+registros[j].chuvasMes[i];
        }
    }
    for(j=25; j<50; j++)
    {
        ITAIACOCA[j-25].ano=registros[j].ano;
        for(i=0; i<12; i++)
        {
            ITAIACOCA[j-25].chuva=ITAIACOCA[j-25].chuva+registros[j].chuvasMes[i];
        }
    }
    for(j=50; j<66; j++)
    {
        UVAIA[j-50].ano=registros[j].ano;
        for(i=0; i<12; i++)
        {
            UVAIA[j-50].chuva=UVAIA[j].chuva+registros[j].chuvasMes[i];
        }
    }



    //printf("\nbocaina: %4d | itaiacoca: %4d | uvaia: %4d |\n", bocaina, itaiacoca, uvaia);

    int opcao;
    while(opcao!=5)
    {
        printf("*******MENU*******\n 1-Media de cada mes\n 2-Media de cada ano\n 3-Media com todas as estacoes\n 4-Todos os registros\n 5-sair\nopcao: ");
        scanf("%d", &opcao);
        switch(opcao)
        {
        case 1:
            {
                // --- Impressão em formato de tabela ---
                printf("\n%-10s | ", "Estacao");
                const char* meses[] = {"Jan", "Fev", "Mar", "Abr", "Mai", "Jun",
                           "Jul", "Ago", "Set", "Out", "Nov", "Dez"};
                for (i = 0; i < 12; i++) {
                printf(" %6s", meses[i]);
                }
                printf("\n");
                printf("---------------------------------------------------------------------------------------------------\n");

                printf("%-10s | ", registros[0].estacao);
                for (j = 0; j < 12; j++) {
                if (registros[i].chuvasMes[j] == 0) {
                    printf(" %5s  ", "-");
                } else {
                    printf(" |%4.2f|", soma1[j]/25);
                }

            }
            printf("\n");
            printf("%-10s | ", registros[25].estacao);
                for (j = 0; j < 12; j++) {
                if (registros[i].chuvasMes[j] == 0) {
                    printf(" %4s", "-");
                } else {
                    printf(" |%4.2f|", soma1[j]/25);
                }
            }
            printf("\n");
            printf("%-10s | ", registros[50].estacao);
                for (j = 0; j < 12; j++) {
                if (registros[i].chuvasMes[j] == 0) {
                    printf(" %4s", "-");
                } else {
                    printf(" |%4.2f|", soma1[j]/16);
                }
            }
            printf("\nMINIMOS: \nBocaina: %d, Itaiacoca: %d, Uvaia: %d\n", registros[minimo1].chuvasMes, registros[minimo2].chuvasMes,
                       registros[minimo3].chuvasMes);
            printf("MAXIMOS: \nBocaina: %d, Itaiacoca: %d, Uvaia: %d\n", registros[maximo1].chuvasMes, registros[maximo2].chuvasMes,
                       registros[maximo3].chuvasMes);
            printf("\n");

               break;
            }
        case 2:
            {
                break;
            }
        case 3:
            {
                break;
            }
        case 4:
            {
                // --- Impressão em formato de tabela ---
                printf("\n%-10s | %-4s |", "Estacao", "Ano");
                const char* meses[] = {"Jan", "Fev", "Mar", "Abr", "Mai", "Jun",
                           "Jul", "Ago", "Set", "Out", "Nov", "Dez"};
                for (i = 0; i < 12; i++) {
                printf(" %4s", meses[i]);
                }
                printf("\n");
                printf("-------------------------------------------------------------------------------\n");

                for (i = 0; i < contador_registros; i++) {
                printf("%-10s | %4d |", registros[i].estacao, registros[i].ano);
                for (j = 0; j < 12; j++) {
                if (registros[i].chuvasMes[j] == 0) {
                    printf(" %4s", "-");
                } else {
                    printf(" %4d", registros[i].chuvasMes[j]);
                }
            }
            printf("\n");
    }
                break;
            }
        case 5: break;
        }
    }

    return 0;
}
