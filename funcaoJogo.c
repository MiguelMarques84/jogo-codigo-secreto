#include "tpPuca.h"
#include "cores.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

void jogo(Partida *partida)
{
    Jogador player = partida->player;

    int voltarMenu = 0, continuaJogo = 0;
    int retorno, valido;
    int qtdCores;
    int *sequenciaSecreta;
    int **sequenciaJogador;
    char *comparacao = NULL, *aleatorio = NULL;
    char c, voltaMenu;

    if (partida->qtdCores == 0)  //se n tiver partida sendo carregada, inicializa do zero
        qtdCores = player.nivel + 3;
    else
        qtdCores = partida->qtdCores;

    system("clear");
    imprimeCaixa("Codigo Secreto!", 0);
    imprimeTabelaCores(player.nivel);

    switch(player.nivel)
    {

        case 1:
            imprimeCaixa(("                 Nível: " BOLD(GREEN("Fácil")) ", 4 cores             "), 0);

            break;

        case 2:
            imprimeCaixa(("                 Nível: " BOLD(YELLOW("Médio")) ", 5 cores             "), 0);
            break;

        case 3:
            imprimeCaixa(("                Nível: " BOLD(RED("Difícil")) ", 6 cores            "), 0);
            break;

    }



    if (partida->sequenciaSecreta == NULL)  //apenas se a partida n estiver sendo carregada
    {
        sequenciaSecreta = malloc(qtdCores * sizeof(int));

        sequenciaJogador = malloc(player.tentativas * sizeof(int *));

        for (int i = 0; i < player.tentativas; i++)
            sequenciaJogador[i] = malloc(qtdCores * sizeof(int));

        geraSequencia(sequenciaSecreta, qtdCores);

        partida->sequenciaSecreta = sequenciaSecreta;
        partida->sequenciaJogador = sequenciaJogador;
        partida->qtdCores = qtdCores;
    }
    else
    {
        continuaJogo = 1;  //variavel pra mostrar que o jogo está sendo continuado
        sequenciaSecreta = partida->sequenciaSecreta;
        sequenciaJogador = partida->sequenciaJogador;
    }

    printf("\n");
    imprimeRecuo("Descubra a sequência!", COMPRIMENTO_LINHA);
    imprimeInteracao("Descubra a sequência!\n");
    imprimeRecuo("(Digite 0 para voltar ao MENU)", COMPRIMENTO_LINHA);
    imprimeInteracao("(Digite 0 para voltar ao MENU)");
    int valida = 0;

    if(continuaJogo)  //se o jogo estiver sendo carregado, deve mostrar quais foram as sequencias até entao
    {
        for(int i = 0 ; i < partida->tentativaAtual ; i++)  //mostra do zero até a ultima tentativa salva
        {
            printf("\n\n\n");
            imprimeEspaco(RECUOPADRAO);
            printf("► Tentativa %d de %d: \n", i + 1, player.tentativas);

            printf("\n");
            imprimeInteracao("► Sua sequência: ");

            for(int j = 0; j < qtdCores ; j++)
            {

                switch (sequenciaJogador[i][j])
                {
                    case 1:
                        printf(BG_RED("  ") " ");
                        break;

                    case 2:
                        printf(BG_BLUE("  ") " ");
                        break;

                    case 3:
                        printf(BG_GREEN("  ") " ");
                        break;

                    case 4:
                        printf(BG_YELLOW("  ") " ");
                        break;

                    case 5:
                        printf(BG_MAGENTA("  ") " ");
                        break;

                    case 6:
                        printf(BG_WHITE("  ") " ");
                        break;
                }
            }
            printf("\n\n");
            imprimeInteracao("► Gabarito: ");
            comparacao = comparaSequencias(sequenciaSecreta, sequenciaJogador[i], qtdCores); //compara
            aleatorio = comparacaoAleatorio(comparacao, qtdCores); //randomiza gabarito
            for (int j = 0; j < qtdCores; j++)
            {
                switch (aleatorio[j])
                {
                    case 'C':
                        printf(BG_GREEN("  ") " ");
                        break;

                    case 'E':
                        printf(BG_YELLOW("  ") " ");
                        break;

                    default:
                        printf(BG_RED("  ") " ");
                }
            }


        }

        free(comparacao);
        free(aleatorio);

        comparacao = NULL;
        aleatorio = NULL;
    }

    for (int i = partida->tentativaAtual; i < player.tentativas; i++) //comeca de onde parou quando salvou
    {
        partida->tentativaAtual = i;
        partida->player = player;

        printf("\n\n\n");
        imprimeEspaco(RECUOPADRAO);
        printf("► Tentativa %d de %d: ", i + 1, player.tentativas);

        do
        {
            retorno = leSequencia(sequenciaJogador[i], qtdCores);
            voltaMenu = '\0';

            if(retorno == -1)  //se colocar 0 pra voltar ao menu
            {
                do
                {

                    valido = 1;  //pra ver se n digitou mais letra

                    imprimeEspaco(RECUOPADRAO);
                    printf(BOLD(YELLOW("► Deseja voltar ao menu principal? (S/N):")) " ");
                    scanf(" %c", &voltaMenu);
                    printf("\n");
                    valida = 0;
                    voltaMenu = toupper(voltaMenu);

                    while ((c = getchar()) != '\n' && c != EOF)
                    {
                        if (!isspace(c))
                            valido = 0;
                    }


                } while((voltaMenu != 'S' && voltaMenu != 'N') || !valido);  //apenas validacao das letras e se n digitou mais nada

            }

            else  //se nao for -1, pode ser 1 ou 0
            {
                valida = !retorno;  //variavel valida pra nova verificação
            }

            if(valida)  //se retornar 1 é pq foi erro
            {
                imprimeInteracao("Sequência inválida!\n");
                imprimeInteracao("► ");
            }

        }while(valida); //só acaba quando retornar zero, que foi aceito

        if(voltaMenu == 'S' || voltaMenu == 's')
        {
            voltarMenu = 1;
            if (comparacao != NULL)  //se começar o jogo e já der o '0' pra voltar, ainda n tem essa flag no comparacao
                comparacao[qtdCores] = '?';
            printf("\n");
            imprimeCaixa("Voltando ao MENU...", 0);
            fflush(stdout);
            usleep(800000);
            system("clear");
            return;
        }
        else if(voltaMenu == 'N' || voltaMenu == 'n')
        {
            i--;  //para n avançar o gasto de tentativas
            if (comparacao != NULL)
                comparacao[qtdCores] = '?';
            printf("\n");
            imprimeEspaco(RECUOPADRAO);
            printf(BOLD(GREEN("Continuando a partida...")));

            continue;
        }

        comparacao = comparaSequencias(sequenciaSecreta, sequenciaJogador[i], qtdCores); //compara
        aleatorio = comparacaoAleatorio(comparacao, qtdCores); //retorna desordenado

        if(comparacao[qtdCores] != '?')
        {
            printf("\n");
            imprimeInteracao("► Sua sequência: ");

            for (int j = 0; j < qtdCores; j++)
            {
                switch (sequenciaJogador[i][j])
                {
                    case 1:
                        printf(BG_RED("  ") " ");
                        break;

                    case 2:
                        printf(BG_BLUE("  ") " ");
                        break;

                    case 3:
                        printf(BG_GREEN("  ") " ");
                        break;

                    case 4:
                        printf(BG_YELLOW("  ") " ");
                        break;

                    case 5:
                        printf(BG_MAGENTA("  ") " ");
                        break;

                    case 6:
                        printf(BG_WHITE("  ") " ");
                        break;
                }
            }

            printf("\n\n");
            imprimeInteracao("► Gabarito: ");

            for (int j = 0; j < qtdCores; j++)
            {
                switch (aleatorio[j])
                {
                    case 'C':
                        printf(BG_GREEN("  ") " ");
                        break;

                    case 'E':
                        printf(BG_YELLOW("  ") " ");
                        break;

                    default:
                        printf(BG_RED("  ") " ");
                }
            }
        }

        if(comparacao[qtdCores] == '!')
        {
            Jogador ranking = player;
            ranking.tentativas = i + 1;
            partida->player = player;
            int posicao = salvaRanking(ranking);
            printf("\n\n\n");
            imprimeEspaco(RECUOPADRAO);
            printf(BOLD(GREEN("Parabéns! ")));
            printf("Você decifrou o código secreto!\n");
            imprimeEspaco(RECUOPADRAO);

            if(i+1 > 1){
                printf("Você utilizou %d tentativas para resolver no nível %d!\n", i+1, player.nivel); 
            }

            else{
                printf("Você utilizou %d tentativa para resolver no nível %d!\n", i+1, player.nivel);  //se resolver com uma tentativa, é singular, só isso
            }

            imprimeEspaco(RECUOPADRAO);
            if(posicao != -1)  //return -1 quer dizer q ficou de fora
            {
                printf("Você ficou na %dª posição do ranking!\n", posicao);
            }

            else
            {
                printf("Você não ficou entre os 10 melhores jogadores!\nAcesse o ranking no menu para saber quem você deve superar!\n");
            }
            delayTitulos();
            delayTitulos();
            delayTitulos();

            free(comparacao);
            free(aleatorio);

            free(sequenciaSecreta);
            for (int i = 0; i < player.tentativas; i++)
            {
                free(sequenciaJogador[i]);
            }

            free(sequenciaJogador);

            partida->sequenciaSecreta = NULL;
            partida->sequenciaJogador = NULL;
            partida->qtdCores = 0;
            partida->tentativaAtual = 0;

            return;
        }
        else if(i+1 == player.tentativas && comparacao[qtdCores] == '\0')
        {
            printf("\n\n\n");
            imprimeEspaco(RECUOPADRAO);
            printf(BOLD(RED("Derrota! ")));
            printf("O código não foi desvendado.\n");
            imprimeInteracao("Você usou todas as tentativas e não solucionou o mistério.\n\n");
            imprimeRecuo("A sequência correta era:", COMPRIMENTO_LINHA);
            imprimeEspaco(RECUOPADRAO);
            printf("A sequência correta era:\n\n");
            imprimeEspaco(RECUOPADRAO);

            if(player.nivel == 1)
            {
                imprimeRecuo("           ", COMPRIMENTO_LINHA); //espaços para representar o tamanho das cores para centralizar
            }
            else if(player.nivel == 2)
            {
                imprimeRecuo("              ", COMPRIMENTO_LINHA);
            }
            else
            {
                imprimeRecuo("                 ", COMPRIMENTO_LINHA);
            }

            for (int j = 0; j < qtdCores; j++)
            {
                switch (sequenciaSecreta[j])
                {
                    case 1:
                        printf(BG_RED("  ") " ");
                        break;

                    case 2:
                        printf(BG_BLUE("  ") " ");
                        break;

                    case 3:
                        printf(BG_GREEN("  ") " ");
                        break;

                    case 4:
                        printf(BG_YELLOW("  ") " ");
                        break;

                    case 5:
                        printf(BG_MAGENTA("  ") " ");
                        break;

                    case 6:
                        printf(BG_WHITE("  ") " ");
                        break;
                }
            }
            printf("\n");

            imprimeEspaco(RECUOPADRAO);

            if(player.nivel == 1)
            {
                imprimeRecuo("            ", COMPRIMENTO_LINHA); //espaços para representar o tamanho das cores para centralizar
            }
            else if(player.nivel == 2)
            {
                imprimeRecuo("               ", COMPRIMENTO_LINHA);
            }
            else
            {
                imprimeRecuo("                  ", COMPRIMENTO_LINHA);
            }

            for(int j = 0 ; j < qtdCores ; j++)
            {

                printf("%d ", sequenciaSecreta[j]);

                if(j != qtdCores -1)
                {
                    printf("- ");
                }

            }

            delayTitulos();
            delayTitulos();
            delayTitulos();
        }

        free(comparacao);
        free(aleatorio);

        comparacao = NULL;
        aleatorio = NULL;
    }

    free(comparacao);
    free(aleatorio);

    if(!voltarMenu)
    {
        free(sequenciaSecreta);

        for (int i = 0; i < player.tentativas; i++)
        {
            free(sequenciaJogador[i]);
        }

        free(sequenciaJogador);


    }

    partida->sequenciaSecreta = NULL;
    partida->sequenciaJogador = NULL;
    partida->qtdCores = 0;
    partida->tentativaAtual = 0;

}