#include "tpPuca.h"
#include "cores.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

void menu(Partida *partida)
{
    char menuTitulo[] = BOLD(WHITE("MENU"));
    char opcao[100];

    int k = 0;
    int pos = 0;

    imprimeCaixa(menuTitulo, 1);

    imprimeLinhasMenu(" ► N - Novo jogo ");
    imprimeLinhasMenu(" ► C - Carregar jogo ");
    imprimeLinhasMenu(" ► S - Salvar jogo ");
    imprimeLinhasMenu(" ► R - Ranking ");
    imprimeLinhasMenu(" ► A - Ajuda ");
    imprimeLinhasMenu(" ► X - Sair ");

    imprimeEspaco(RECUOPADRAO);

    printf(TAB_BL);
    imprimeLinha(COMPRIMENTO_LINHA);
    printf(TAB_BR);

    printf("\n");

    do
    {
        pos = 0;
        k = 0;

        imprimeInteracao(" ► Digite sua opcao: ");

        fgets(opcao, sizeof(opcao), stdin);

        while (isspace(opcao[pos]))
        {
            pos++;             //contando quantos espaços tem antes de aparecer a primeira letra da opção (jogador vai poder digitar "   N" por exemplo
        }

        opcao[pos] = toupper(opcao[pos]);

        for (int i = 0; opcao[i] != '\0'; i++)
        {
            if (!isspace(opcao[i]))
            {
                k++;  //verificando se foi digitada mais de uma letra
            }
        }

        if ((k != 1) ||
            (opcao[pos] != 'N' &&
            opcao[pos] != 'C' &&
            opcao[pos] != 'S' &&
            opcao[pos] != 'R' &&  //mais de uma letra digitada ou letra que não está no menu
            opcao[pos] != 'A' &&
            opcao[pos] != 'X'))
        {
            imprimeInteracao("Opção inválida!");
            printf("\n\n");
        }

    }
    while ((k != 1) ||
        (opcao[pos] != 'N' &&
        opcao[pos] != 'C' &&
        opcao[pos] != 'S' &&
        opcao[pos] != 'R' &&  //nao parar de perguntar enquanto nao houver resposta condizente
        opcao[pos] != 'A' &&
        opcao[pos] != 'X'));

    switch (opcao[pos])
    {
        case 'N':
            opcaoNovoJogo(partida);
            break;

        case 'C':
            if(carregarJogo(partida))
                jogo(partida);
            break;

        case 'S':

            if ((*partida).sequenciaSecreta == NULL)  //se a struct vier vazia, n tem como salvar jogo
            {
                imprimeInteracao("Nenhuma partida em andamento.\n");  
            }
            else
            {
                salvarJogo(partida);
            }
            break;

        case 'R':
            opcaoRanking();
            break;

        case 'A':
            opcaoAjuda();
            break;

        case 'X':
            opcaoSair(partida);
            break;
    }
}

void opcaoNovoJogo(Partida *partida)
{
    partida->sequenciaSecreta = NULL;
    partida->sequenciaJogador = NULL;
    partida->qtdCores = 0;
    partida->tentativaAtual = 0;

    Jogador player; //struct

    printf("\n");

    imprimeInteracao("Carregando...");

    delayTitulos();

    system("clear");

    printf("\n");

    imprimeCaixa("Novo Jogo", 0);

    delayTitulos();

    imprimeInteracao("► Digite seu nome: ");
    fgets(player.nome, sizeof(player.nome), stdin); //qualquer nome é valido, principalmente por se tratar de um jogo, onde o usuario digita o nome que quer
    player.nome[strcspn(player.nome, "\n")] = '\0';  //troca o \n por \0, especialmente por conta da hora de salvar no arquivo, o \n faz pular uma linha dentro do arquivo

    do
    {
        printf("\n\n");

        imprimeInteracao("► Escolha o nível: ");

        printf("\n\n");

        imprimeTabelaNiveis();

        imprimeInteracao("►  ");

        char entrada[100];

        if (fgets(entrada, sizeof(entrada), stdin) == NULL)  //tratamento da entrada de escolher o nivel
        {
            system("clear");
            printf("\n");
            imprimeInteracao("Valor inválido!\n");
            continue;
        }

        if (strlen(entrada) != 2 || entrada[1] != '\n')
        {
            system("clear");
            printf("\n");
            imprimeInteracao("Valor inválido!\n");
            continue;
        }

        if (entrada[0] < '1' || entrada[0] > '3')
        {
            system("clear");
            printf("\n");
            imprimeInteracao("Número fora do intervalo!\n");
            continue;
        }

        player.nivel = entrada[0] - '0';

    } while (player.nivel < 1 || player.nivel > 3);

    switch (player.nivel)
    {
        case 1:
            player.tentativas = 10;
            break;

        case 2:
            player.tentativas = 12;
            break;

        case 3:
            player.tentativas = 15;
            break;
    }

    (*partida).player = player;

    printf("\n");

    imprimeInteracao("Carregando...");

    delayTitulos();

    system("clear");

    printf("\n");
    jogo(partida);
}

int carregarJogo(Partida *partida)
{
    FILE *arquivo;
    char nomeArquivo[100];
    char nomeCompleto[110];

    Partida *p = partida;

    imprimeInteracao("Nome do arquivo: ");
    scanf("%99s", nomeArquivo);  //limitando em 100 caracteres, pra evitar que dê ruim no arquivo, fiz a mesma coisa na hora de salvar o nome dele

    sprintf(nomeCompleto, "%s.cor", nomeArquivo);

    arquivo = fopen(nomeCompleto, "r");

    if (arquivo == NULL)
    {
        imprimeInteracao("Erro ao abrir o arquivo!\n");
        limpaBuffer();
        return 0;
    }

    fscanf(arquivo, "%49[^\n]\n", p->player.nome);  //le o nome ate 49 caracteres e ate encontrar uma quebra de linha
    fscanf(arquivo, "%d", &p->player.nivel);
    p->qtdCores = p->player.nivel + 3;

    switch (p->player.nivel)
    {
        case 1:
            p->player.tentativas = 10;
            break;

        case 2:
            p->player.tentativas = 12;
            break;

        case 3:
            p->player.tentativas = 15;
            break;
    }

    p->sequenciaSecreta = malloc(p->qtdCores * sizeof(int));

    for (int i = 0; i < p->qtdCores; i++)
    {
        fscanf(arquivo, "%d", &p->sequenciaSecreta[i]);
    }
    
    fscanf(arquivo, "%d", &p->tentativaAtual);//tentativa atual serve pra saber quantas tentativas foram feitas

    p->sequenciaJogador = malloc(p->player.tentativas * sizeof(int *));

    for(int i = 0; i < p->player.tentativas ; i++)
    {
        p->sequenciaJogador[i] = malloc(p->qtdCores * sizeof(int));
    }

    for(int i = 0 ; i < p->tentativaAtual ; i++)
    {

        for(int j = 0 ; j < p->qtdCores ; j++)
        {

            fscanf(arquivo, "%d", &p->sequenciaJogador[i][j]);

        }

    }

    fclose(arquivo);

    return 1;
}

void salvarJogo(Partida *partida)
{
    Partida p = *partida;

    FILE *arquivo;
    char nome[100];
    char nomeArquivo[110];

    imprimeInteracao("Nome do arquivo: ");
    scanf("%99s", nome);  //limita ate 99 caracteres 

    sprintf(nomeArquivo, "%s.cor", nome);

    arquivo = fopen(nomeArquivo, "w");

    if (arquivo == NULL)
    {
        imprimeInteracao(BOLD(RED("Erro ao criar o arquivo!\n")));
        return;
    }

    fprintf(arquivo, "%s\n", p.player.nome);  //printa na sequencia que pede no pdf
    fprintf(arquivo, "%d\n", p.player.nivel);
    for(int i = 0 ; i < p.qtdCores ; i++)
        fprintf(arquivo, "%d ", p.sequenciaSecreta[i]);
    fprintf(arquivo, "\n");
    fprintf(arquivo, "%d\n", p.tentativaAtual);

    for (int i = 0; i < p.tentativaAtual; i++)
    {
        for (int j = 0; j < p.qtdCores; j++)
        {
            fprintf(arquivo, "%d ", p.sequenciaJogador[i][j]);
        }
        fprintf(arquivo, "\n");
    }

    fclose(arquivo);

    partida->sequenciaSecreta = NULL;  //depois que tudo foi salvo, já pode limpar tudo da struct
    partida->sequenciaJogador = NULL;
    partida->qtdCores = 0;
    partida->tentativaAtual = 0;

    imprimeInteracao(BOLD(GREEN("Jogo salvo com sucesso!\n")));
}

void opcaoRanking()
{
    FILE *arquivo = fopen("ranking.rnk", "rb");
    Ranking ranking;
    int posicao = 1;

    printf("\n");
    imprimeInteracao("Carregando...");
    delayTitulos();
    system("clear");
    printf("\n");

    imprimeCaixa("RANKING", 0);

    if (arquivo == NULL)
    {
        printf("\n");
        imprimeInteracao(BOLD(RED("Nenhum ranking encontrado.\n")));
        return;
    }

    printf("\n");

    imprimeInteracao(BOLD("POS   NOME                       NIVEL   TENTATIVAS\n"));
    imprimeInteracao("--------------------------------------------------\n");

    while (posicao <= 10 && fread(&ranking, sizeof(Ranking), 1, arquivo) == 1)  //ler ate chegar na ultima posicao ou ate n ter mais nada
    {
        imprimeEspaco(RECUOPADRAO);

        printf("%2d    %-25s", posicao, ranking.nome);  //salvando dando espaçamento, só descobri q isso existia agora no final :(

        switch (ranking.nivel)
        {
            case 1:
                printf(BOLD(GREEN("Fácil      ")));
                break;

            case 2:
                printf(BOLD(YELLOW("Médio      ")));
                break;

            case 3:
                printf(BOLD(RED("Difícil    ")));
                break;
        }

        printf("%2d\n", ranking.tentativas);
        posicao++;
    }

    fclose(arquivo);

    printf("\n");
    imprimeInteracao(BOLD("► Pressione ENTER para voltar ao menu.") " ");
    char c = getchar();  //detecta o enter
    
    if(c != '\n')   //se digitar algo alem de \n
        limpaBuffer();

}

void opcaoAjuda()
{
    imprimeInteracao("Carregando...");
    delayTitulos();

    system("clear");

    printf("\n");
    imprimeCaixa("AJUDA", 0);
    delayTitulos();
    delayTitulos();

    printf("\n");
    imprimeEspaco(RECUOPADRAO);
    imprimeRecuo("---------------------OBJETIVO---------------------", COMPRIMENTO_LINHA);
    printf(BOLD(RED("---------------------OBJETIVO---------------------")));
    printf("\n\n");
    imprimeInteracao(BOLD(GREEN("Descubra a sequência secreta de cores antes que suas")));
    printf("\n");
    imprimeInteracao(BOLD(GREEN("tentativas acabem.")));
    printf("\n\n");
    imprimeInteracao(BOLD(MAGENTA("Cada número representa uma cor.")));
    printf("\n");

    imprimeTabelaCores(3);
    printf("\n");

    imprimeEspaco(RECUOPADRAO);
    imprimeRecuo("Niveis diponiveis:", COMPRIMENTO_LINHA);
    printf(BOLD(CYAN("Níveis disponíveis:")));
    printf("\n");
    imprimeTabelaNiveis();

    fflush(stdout);
    usleep(4000000);

    printf("\n");
    imprimeCaixa("REGRA DO JOGO", 0);
    printf("\n\n");
    imprimeInteracao(BOLD(YELLOW("Digite uma sequência contendo exatamente a quantidade\n")));
    imprimeInteracao(BOLD(YELLOW("de cores do nível escolhido.")));
    printf("\n\n");
    imprimeInteracao(BOLD(WHITE("Exemplo (nível Fácil):")));
    printf("\n\n");
    imprimeInteracao( BOLD(CYAN("► ")) BOLD(RED("1 ")) BOLD(GREEN("3 ")) BOLD(BLUE("2 ")) BOLD(YELLOW("4")));
    printf("\n\n");
    imprimeInteracao(BOLD(WHITE("As cores podem se repetir.")));
    printf("\n\n");
    imprimeInteracao(BOLD(WHITE("Respeite estritamente os espaços entre as cores.")));

    fflush(stdout);
    usleep(4000000);

    printf("\n\n\n");
    imprimeEspaco(RECUOPADRAO);
    imprimeRecuo("---------------------GABARITO---------------------", COMPRIMENTO_LINHA);
    printf(BOLD(MAGENTA("---------------------GABARITO---------------------")));
    printf("\n\n");
    imprimeInteracao(BOLD(GREEN("Após cada tentativa, o jogo mostra um gabarito formado\n")));
    imprimeInteracao(BOLD(GREEN("por quadrados coloridos.")));
    printf("\n\n");
    imprimeInteracao(BG_GREEN("  ") " ");
    printf(BOLD(GREEN("Verde\n")));
    imprimeInteracao("Cor ");
    printf(BOLD(GREEN("correta ")));
    printf("na posição correta.\n\n");

    imprimeInteracao(BG_YELLOW("  ") " ");
    printf(BOLD(YELLOW("Amarelo\n")));
    imprimeInteracao("Cor ");
    printf(BOLD(YELLOW("existente ")));
    printf("na sequência, mas na posição errada.\n\n");

    imprimeInteracao(BG_RED("  ") " ");
    printf(BOLD(RED("Vermelho\n")));
    imprimeInteracao("Essa cor ");
    printf(BOLD(RED("não ")));
    printf("faz parte da sequência secreta.\n\n");
    imprimeEspaco(RECUOPADRAO);

    fflush(stdout);
    usleep(4000000);

    printf(BOLD(CYAN("---------------------IMPORTANTE---------------------")));
    printf("\n\n");
    imprimeInteracao(BOLD(GREEN("► A ordem do gabarito é aleatória\n")));
    imprimeInteracao(BOLD(GREEN("► Não é possível saber a posição exata das cores apenas\n")));
    imprimeInteracao(BOLD(GREEN("observando o gabarito.\n")));
    imprimeInteracao(BOLD(GREEN("► Utilize as informações de todas as tentativas para\n")));
    imprimeInteracao(BOLD(GREEN("descobrir a combinação.\n\n")));

    imprimeInteracao(BOLD(WHITE("► Pressione ENTER para voltar ao MENU:   ")));
    char c = getchar();

    if(c != '\n')   //se digitar algo alem de \n
        limpaBuffer();

    system("clear");
}

void opcaoSair(Partida *partida)
{
    char opcao;

    if (partida->sequenciaSecreta != NULL)
    {
        do
        {
            imprimeInteracao("Existe uma partida em andamento. Deseja salvá-la? (S/N): ");
            scanf(" %c", &opcao);
            opcao = toupper(opcao);
            limpaBuffer();
        }
        while (opcao != 'S' && opcao != 'N');

        if (opcao == 'S')
        {
            salvarJogo(partida);
        }
    }

    printf("\n");
    imprimeCaixa("Saindo...", 0);
    fflush(stdout);
    usleep(1000000);
    system("clear");
    exit(0);
}
