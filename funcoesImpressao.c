#include "tpPuca.h"
#include "cores.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

void imprimeEspaco(int espaco)
{
    for (int i = 0; i < espaco; i++)
    {
        printf(" ");  //impressao de espaço a partir de um número enviado por parâmetro
    }
}

void imprimeLinha(int comprimento)
{
    for (int i = 0; i < comprimento; i++)
    {
        printf(TAB_HOR);    //impressao de linha a partir de um número enviado por parâmetro
    }
}

void imprimeRecuo(char frase[], int tamanho)
{
    int recuo;
    int tamanhoFrase = strlen(frase);
    if (tamanhoFrase < tamanho)
    {
        recuo = (tamanho - tamanhoFrase) / 2;  //funcao para dar o espaço para centralizar uma frase em algum tamanho específico, usada mais para centralizar com as tabelas
        imprimeEspaco(recuo);
    }
    else
    {
        imprimeEspaco(tamanho);   //se a frase for maior doq o tamanho especificado, só dá o espaço padrao
    }

}

void imprimeCaixa(char frase[], int tipo)
{
    int recuoCaixa = 0;
    int tamanhoFrase;
    if(tipo)  //coloquei esse if pq o caso do "MENU" é diferente dos outros por causa do codigo ANSI
    {
        tamanhoFrase = strlen("MENU"); //a frase q eu mando pro menu tem codigo ANSI, aí da erro no strlen
    }

    else
    {
        tamanhoFrase = strlen(frase);
    }

    if (!(tamanhoFrase % 2))
    {
        recuoCaixa = (COMPRIMENTO_LINHA - tamanhoFrase) / 2;  //mesma logica do imprime recuo só q atribuindo a uma variável o valor
    }
    else
    {
        recuoCaixa = ((COMPRIMENTO_LINHA - tamanhoFrase - 2) / 2) + 1;  //fui testando valores e deu nisso
    }

    printf("\n");

    imprimeEspaco(RECUOPADRAO);
    printf(TAB_TL);
    imprimeLinha(COMPRIMENTO_LINHA);
    printf(TAB_TR "\n");

    imprimeEspaco(RECUOPADRAO);
    printf(TAB_VER);

    imprimeEspaco(recuoCaixa);  //lógica para montagem da caixa

    if(tipo)
    {
        printf("%s ", frase); //para tratar o erro de usar o bold
    }
    else
    {
        printf("%s", frase);
    }

    imprimeEspaco(recuoCaixa);
    printf(TAB_VER "\n");
    imprimeEspaco(RECUOPADRAO);

    if(tipo)
    {
        printf(TAB_ML); //praticamente oq muda em relação à outra é que nesse precisa desse ML que vai fazer a junção com as linhas de baixo da caixa do MENU
        imprimeLinha(COMPRIMENTO_LINHA);
        printf(TAB_MR);
    }

    else
    {
        printf(TAB_BL);
        imprimeLinha(COMPRIMENTO_LINHA);
        printf(TAB_BR);
    }

    printf("\n");
}

void imprimeLinhasMenu(char frase[])
{
    int tamanhoFrase = strlen(frase);
    imprimeEspaco(RECUOPADRAO);

    printf(TAB_VER);
    printf("%s", frase);

    int espacoLateral = COMPRIMENTO_LINHA - tamanhoFrase + 2;

    imprimeEspaco(espacoLateral);

    printf(TAB_VER);
    printf("\n");
}

void imprimeInteracao(char frase[])
{
    imprimeEspaco(RECUOPADRAO);  //impressão das frases já com o recuo padrão pra evitar repetição
    printf("%s", frase);
}

void imprimeLinhaTabela(char numero[], char dificuldade[], char descricao[])
{
    printf(TAB_VER);
    printf(" %s ", numero);
    printf(TAB_VER);
    printf(" %s ", dificuldade);
    printf(TAB_VER);
    printf(" %s ", descricao);
    printf(TAB_VER);
    printf("\n");
}

void imprimeTabelaNiveis()
{
    int recuo = ((COMPRIMENTO_LINHA - 40) / 2) + RECUOPADRAO;

    imprimeEspaco(recuo);

    printf(TAB_TL);
    imprimeLinha(3); //espaço do numero
    printf(TAB_TJ);
    imprimeLinha(10); //espaco do nivel
    printf(TAB_TJ);
    imprimeLinha(26); //espaço das cores e tentativas
    printf(TAB_TR "\n");

    imprimeEspaco(recuo);
    imprimeLinhaTabela("1", " Fácil  ", " 4 cores, 10 tentativas ");

    imprimeEspaco(recuo);
    imprimeLinhaTabela("2", " Médio  ", " 5 cores, 12 tentativas ");

    imprimeEspaco(recuo);
    imprimeLinhaTabela("3", "Difícil ", " 6 cores, 15 tentativas ");

    imprimeEspaco(recuo);

    printf(TAB_BL);
    imprimeLinha(3);
    printf(TAB_BJ);
    imprimeLinha(10);
    printf(TAB_BJ);
    imprimeLinha(26);
    printf(TAB_BR "\n");
}

void imprimeTabelaCores(int nivel)
{
    printf("\n");

    imprimeInteracao(BOLD(YELLOW("Cores disponiveis:")));
    printf("\n");

    imprimeEspaco(RECUOPADRAO);

    printf(TAB_TL);
    imprimeLinha(3); //espaco do numero na tabela
    printf(TAB_TJ);
    imprimeLinha(COMPRIMENTO_LINHA - 4);
    printf(TAB_TR "\n");

    imprimeEspaco(RECUOPADRAO);

    printf(TAB_VER);
    printf(BOLD(RED(" 1 ")));
    printf(TAB_VER);

    imprimeRecuo("VERMELHO", COMPRIMENTO_LINHA - 4);
    printf(BOLD(RED("VERMELHO ")));
    imprimeRecuo("VERMELHO", COMPRIMENTO_LINHA - 4);

    printf(TAB_VER "\n");

    imprimeEspaco(RECUOPADRAO);

    printf(TAB_VER);
    printf(BOLD(BLUE(" 2 ")));
    printf(TAB_VER);

    imprimeRecuo("AZUL", COMPRIMENTO_LINHA - 4);
    printf(BOLD(BLUE("AZUL ")));
    imprimeRecuo("AZUL", COMPRIMENTO_LINHA - 4);

    printf(TAB_VER "\n");

    imprimeEspaco(RECUOPADRAO);

    printf(TAB_VER);
    printf(BOLD(GREEN(" 3 ")));
    printf(TAB_VER);

    imprimeRecuo("VERDE", COMPRIMENTO_LINHA - 4);
    printf(BOLD(GREEN("VERDE")));
    imprimeRecuo("VERDE", COMPRIMENTO_LINHA - 4);

    printf(TAB_VER "\n");

    imprimeEspaco(RECUOPADRAO);

    printf(TAB_VER);
    printf(BOLD(YELLOW(" 4 ")));
    printf(TAB_VER);

    imprimeRecuo("AMARELO", COMPRIMENTO_LINHA - 4);
    printf(BOLD(YELLOW("AMARELO")));
    imprimeRecuo("AMARELO", COMPRIMENTO_LINHA - 4);

    printf(TAB_VER "\n");

    if (nivel != 1) //se for ou 2 ou 3, a cor 5 será adicionada
    {
        imprimeEspaco(RECUOPADRAO);

        printf(TAB_VER);
        printf(BOLD(MAGENTA(" 5 ")));
        printf(TAB_VER);

        imprimeRecuo("ROXO", COMPRIMENTO_LINHA - 4);
        printf(BOLD(MAGENTA("ROXO ")));
        imprimeRecuo("ROXO", COMPRIMENTO_LINHA - 4);

        printf(TAB_VER "\n");

        if (nivel == 3)
        {
            imprimeEspaco(RECUOPADRAO);

            printf(TAB_VER);
            printf(BOLD(WHITE(" 6 ")));
            printf(TAB_VER);

            imprimeRecuo("LARANJA", COMPRIMENTO_LINHA - 4);
            printf(BOLD(WHITE("LARANJA")));
            imprimeRecuo("LARANJA", COMPRIMENTO_LINHA - 4);

            printf(TAB_VER "\n");
        }
    }

    imprimeEspaco(RECUOPADRAO);

    printf(TAB_BL);
    imprimeLinha(3);
    printf(TAB_BJ);
    imprimeLinha(COMPRIMENTO_LINHA - 4);
    printf(TAB_BR "\n");
}

void tituloMenu()
{
    char *texto[] =
    {
        BOLD(RED("C")),
        BOLD(BLUE("Ó")),
        BOLD(YELLOW("D")),
        BOLD(MAGENTA("I")),
        BOLD(GREEN("G")),
        BOLD(BLUE("O")),
        " ",
        BOLD(CYAN("S")),
        BOLD(MAGENTA("E")),
        BOLD(RED("C")),           //texto letra a letra com cores diversas
        BOLD(BLUE("R")),
        BOLD(YELLOW("E")),
        BOLD(MAGENTA("T")),
        BOLD(GREEN("O")),
        "\n",
    };

    char textoSemCor[] = "C Ó D I G O  S E C R E T O";  //texto sem cor para conseguir usar no strlen, sem ter que ficar contando os caracteres
    char subTitulo[] = "Descubra a combinação escondida!";

    system("clear");
    printf("\n");
    imprimeEspaco(RECUOPADRAO);
    imprimeRecuo(textoSemCor, COMPRIMENTO_LINHA);

    for (int i = 0; i < 15; i++)
    {
        printf("%s", texto[i]);
        fflush(stdout);
        usleep(100000);   //texto digitado com efeito letra a letra
        printf(" ");
    }

    fflush(stdout);
    usleep(500000);
    printf("\n");
    imprimeEspaco(RECUOPADRAO);
    imprimeRecuo(subTitulo, COMPRIMENTO_LINHA);

    printf("%s\n", subTitulo);
}

void delayTitulos()
{
    fflush(stdout);  //tempo de delay q mais usei durante o jogo
    usleep(500000);
}

void limpaBuffer()
{
    char c;

    while ((c = getchar()) != '\n' && c != EOF);
}
