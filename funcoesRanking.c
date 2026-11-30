#include "tpPuca.h"
#include "cores.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>


int salvaRanking(Jogador player)
{
    FILE *arquivo = fopen("ranking.rnk", "rb");
    int qtd = 0;

    Ranking ranking[11];

    if (arquivo != NULL)
    {
        for (qtd = 0; qtd < 10; qtd++)
        {
            if (fread(&ranking[qtd], sizeof(Ranking), 1, arquivo) != 1)  //salva no vetor
            {
                break;
            }
        }

        fclose(arquivo);
    }

    strcpy(ranking[qtd].nome, player.nome);
    ranking[qtd].nivel = player.nivel;
    ranking[qtd].tentativas = player.tentativas;

    qtd++;

    ordenaRanking(ranking, qtd);  //deixa sempre na ordem respeitando os criterios  

    int posicao = -1;

    for (int i = 0; i < qtd; i++)
    {
        if (strcmp(ranking[i].nome, player.nome) == 0 && ranking[i].nivel == player.nivel && ranking[i].tentativas == player.tentativas)
        {
            posicao = i + 1;
            break;
        }
    }

    arquivo = fopen("ranking.rnk", "wb");

    if (arquivo == NULL)
    {
        printf("\n");
        imprimeInteracao(BOLD(RED("Erro ao abrir o arquivo!\n")));
        return -1;
    }

    fwrite(ranking, sizeof(Ranking), qtd, arquivo);

    fclose(arquivo);

    return posicao;
}

void ordenaRanking(Ranking ranking[], int qtd)
{
    Ranking aux;

    for (int i = 0; i < qtd - 1; i++)
    {
        for (int j = i + 1; j < qtd; j++)
        {
            if (ranking[j].tentativas < ranking[i].tentativas || (ranking[j].tentativas == ranking[i].tentativas && ranking[j].nivel > ranking[i].nivel))
            {
                aux = ranking[i];
                ranking[i] = ranking[j];
                ranking[j] = aux;
            }
        }
    }
}
