#ifndef CODIGO_SECRETO
#define CODIGO_SECRETO

#define RECUOPADRAO 60
#define COMPRIMENTO_LINHA 51

typedef struct
{
    char nome[50]; 
    int nivel;
    int tentativas;

} Jogador;

typedef struct
{
    char nome[51];
    int nivel;
    int tentativas;
} Ranking;

typedef struct
{
    Jogador player;

    int qtdCores;

    int *sequenciaSecreta;

    int **sequenciaJogador;

    int tentativaAtual;

} Partida;

char *comparaSequencias(int *sequenciaSecreta, int *sequenciaJogador, int qtdCores);
char* comparacaoAleatorio(char *comparacao, int qtdCores);
void delayTitulos();

void geraSequencia(int *sequencia, int qtdCores);

void imprimeCaixa(char frase[], int tipo);
void imprimeEspaco(int espaco);
void imprimeInteracao(char frase[]);
void imprimeLinha(int comprimento);
void imprimeLinhaTabela(char numero[], char dificuldade[], char descricao[]);
void imprimeLinhasMenu(char frase[]);
void imprimeRecuo(char frase[], int tamanho);
void imprimeTabelaNiveis();
void imprimeTabelaCores(int nivel);

void jogo(Partida *partida);

int leSequencia(int *vetor, int qtdCores);

void limpaBuffer();

void menu(Partida *partida);
void mostraRanking();

void opcaoAjuda();
int carregarJogo(Partida *partida);
void opcaoNovoJogo(Partida *partida);
void opcaoRanking();
void opcaoSair(Partida *partida);
void salvarJogo(Partida *partida);
void ordenaRanking(Ranking ranking[], int n);

int salvaRanking(Jogador player);

void tituloMenu();

#endif