#include "tpPuca.h"
#include "cores.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

void geraSequencia(int *sequencia, int qtdCores)
{
    for (int i = 0; i < qtdCores; i++)
    {
        sequencia[i] = rand() % qtdCores + 1;  //sequencia aleatoria de cores
    }
}

char *comparaSequencias(int *sequenciaSecreta, int *sequenciaJogador, int qtdCores)
{
    char *comparacao = malloc((qtdCores + 1) * sizeof(char)); //esse +1 corresponde ao sinal de verificação '!' que eu deixei no final da string para saber se ele ganhou ou não
    comparacao[qtdCores] = '\0';  //para evitar ficar lixo de memoria nessa posição, pois ela só recebe ! quando ganha
    int auxSecreta[qtdCores];
    int auxJogador[qtdCores];

    for (int i = 0; i < qtdCores; i++)
    {
        comparacao[i] = '-';
        auxSecreta[i] = 0;  //inicializando os vetores
        auxJogador[i] = 0;
    }

    for (int i = 0; i < qtdCores; i++)
    {
        if (sequenciaSecreta[i] == sequenciaJogador[i])
        {
            comparacao[i] = 'C';
            auxSecreta[i] = 1;   //primeiro verifico os que estão correspondentes
            auxJogador[i] = 1;
        }
    }

    int venceu = 1;

    for (int i = 0; i < qtdCores; i++)
    {
        if (comparacao[i] != 'C')
        {
            venceu = 0;  //analiso se já ganhou
            break;
        }
    }

    if (venceu)
    {
        comparacao[qtdCores] = '!';  //se tiver ganhado, já finalizo a função aq já
        return comparacao;
    }

    for (int i = 0; i < qtdCores; i++)
    {
        if (!auxJogador[i]) //se não tiver sido marcada ainda
        {
            for (int j = 0; j < qtdCores; j++)
            {
                if (!auxSecreta[j])
                {
                    if (sequenciaJogador[i] == sequenciaSecreta[j]) //marca todas que existem mas estão em locais diferentes
                    {
                        comparacao[i] = 'E';
                        auxJogador[i] = 1;
                        auxSecreta[j] = 1;
                        break;
                    }
                }
            }
        }
    }

    return comparacao;
}

char* comparacaoAleatorio(char *comparacao, int qtdCores)
{
    char *aux = malloc(qtdCores * sizeof(char)); //nao precisa de ser do mesmo tamanho de char comparacao pois nao precisa do caractere de validação '!'

    for (int i = 0; i < qtdCores; i++)
    {
        aux[i] = comparacao[i];  //copia vetor
    }

    for (int i = qtdCores - 1; i > 0; i--)  //trás pra frente
    {
        int j = rand() % (i + 1);
        char temp = aux[i];
        aux[i] = aux[j];  //faz as trocas
        aux[j] = temp;
    }

    return aux;
}

int leSequencia(int *vetor, int qtdCores)
{
    char c;

    for (int i = 0; i < qtdCores; i++)
    {
        if (scanf("%d", &vetor[i]) != 1) //validacao apenas numeros
        {
            limpaBuffer();
            return 0; //nao validado
        }

        if(vetor[0] == 0)//codigo pra sair
        {
            c = getchar();

            if(c == '\n')//se for apenas 0 e ENTER, pergunta se vai sair msm
                return -1;

            limpaBuffer();//senao, numero zero já está fora do escopo, então encaminha como errado
            return 0;
        }

        if (vetor[i] < 1 || vetor[i] > qtdCores) //dentro do escopo do nivel
        {
            limpaBuffer();
            return 0;
        }
    }

    while ((c = getchar()) != '\n' && c != EOF)  //vai lendo ate acabar a digitação
    {
        if (!isspace(c)) //se nao for espaço ou \n, dá erro
        {
            limpaBuffer();
            return 0;
        }
    }
    return 1;//validado
}
