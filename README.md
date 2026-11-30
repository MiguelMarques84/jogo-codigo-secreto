# 🎨 Código Secreto

Jogo de terminal em C inspirado no clássico **Mastermind**, no qual o jogador precisa descobrir uma sequência secreta de cores usando as dicas dadas a cada tentativa.

> 🎓 **Contexto acadêmico:** este projeto foi desenvolvido como **trabalho prático da disciplina de Introdução à Programação**, no **primeiro semestre do curso de Computação da Universidade Federal de Ouro Preto (UFOP)**.

---

## 📑 Sumário

- [Sobre o jogo](#-sobre-o-jogo)
- [Funcionalidades](#-funcionalidades)
- [Como jogar](#-como-jogar)
- [Níveis de dificuldade](#-níveis-de-dificuldade)
- [Requisitos](#-requisitos)
- [Compilação e execução](#-compilação-e-execução)
- [Menu principal](#-menu-principal)
- [Sistema de salvamento](#-sistema-de-salvamento)
- [Sistema de ranking](#-sistema-de-ranking)
- [Estrutura do projeto](#-estrutura-do-projeto)
- [Conceitos de programação aplicados](#-conceitos-de-programação-aplicados)
- [Detalhes de implementação](#-detalhes-de-implementação)
- [Limitações conhecidas e melhorias futuras](#-limitações-conhecidas-e-melhorias-futuras)
- [Autor](#-autor)

---

## 🎯 Sobre o jogo

O computador sorteia uma **sequência secreta de cores**, representadas por números. A cada tentativa, o jogador digita um palpite e recebe um **gabarito** formado por quadrados coloridos, indicando o quanto ele chegou perto. O objetivo é descobrir o código antes de esgotar o número de tentativas do nível escolhido.

Todo o jogo roda no terminal, com interface colorida feita por **códigos de escape ANSI**, tabelas desenhadas com caracteres Unicode e pequenas animações de texto.

## ✨ Funcionalidades

- 🎮 **Três níveis de dificuldade** (Fácil, Médio e Difícil), com mais cores e mais tentativas conforme o nível.
- 🌈 **Interface colorida** no terminal, com título animado letra a letra, caixas e tabelas desenhadas com caracteres de moldura.
- 🧠 **Gabarito embaralhado**: a ordem das dicas é aleatória, então o jogador não consegue deduzir a posição exata só olhando o resultado.
- 💾 **Salvar e carregar partidas** em arquivos `.cor`.
- 🏆 **Ranking dos 10 melhores jogadores**, persistido em arquivo binário.
- 📖 **Tela de ajuda** com objetivo, tabela de cores, níveis e explicação do gabarito.
- 🛡️ **Validação de entradas**: o programa trata letras, números fora do intervalo, quantidade errada de valores e lixo no buffer.
- ↩️ **Voltar ao menu durante a partida** (digitando `0`), com confirmação, sem perder o jogo em andamento.

## 🕹️ Como jogar

1. No menu, escolha **N** para iniciar um novo jogo.
2. Digite seu nome e escolha o nível.
3. A cada rodada, digite uma sequência com **exatamente a quantidade de cores do nível**, separando os números por **espaço**. Exemplo no nível Fácil:

   ```
   ► 1 3 2 4
   ```

4. Cores **podem se repetir** na sequência secreta e nos palpites.
5. Após cada tentativa, o jogo mostra o seu palpite colorido e o gabarito.

### 🔍 Como ler o gabarito

| Quadrado | Significado |
|----------|-------------|
| 🟩 **Verde** | Cor **correta** na **posição correta** |
| 🟨 **Amarelo** | A cor **existe** na sequência secreta, mas está na **posição errada** |
| 🟥 **Vermelho** | A cor **não faz parte** da sequência secreta (ou já foi totalmente contabilizada) |

> ⚠️ A **ordem dos quadrados do gabarito é aleatória**. Um quadrado verde não corresponde necessariamente à posição em que ele aparece. É preciso cruzar as informações de várias tentativas para chegar à resposta.

### 🎨 Tabela de cores

| Número | Cor | Disponível a partir do nível |
|:------:|-----|:----------------------------:|
| 1 | Vermelho | Fácil |
| 2 | Azul | Fácil |
| 3 | Verde | Fácil |
| 4 | Amarelo | Fácil |
| 5 | Roxo | Médio |
| 6 | Laranja* | Difícil |

\* Por limitações das cores ANSI básicas, a cor 6 é exibida em **branco** no terminal.

### ⌨️ Atalhos durante a partida

- Digite apenas **`0`** e pressione ENTER para pedir o retorno ao menu. O jogo pergunta se você realmente deseja sair (`S`/`N`). Se confirmar, a partida continua em memória e pode ser salva pela opção **S** do menu.

## 📊 Níveis de dificuldade

| Nível | Nome | Cores | Tentativas |
|:-----:|------|:-----:|:----------:|
| 1 | Fácil | 4 | 10 |
| 2 | Médio | 5 | 12 |
| 3 | Difícil | 6 | 15 |

## 🧰 Requisitos

- Compilador **GCC** (ou outro compilador C compatível com C99).
- Sistema **Linux**, **macOS** ou **Windows via WSL**. O programa usa `unistd.h` (`usleep`) e `system("clear")`, então não compila nativamente no Windows sem adaptações.
- Terminal com suporte a:
  - **Cores ANSI**;
  - **UTF-8** (para acentos e caracteres de moldura);
  - **Largura de pelo menos ~115 colunas**. O layout usa um recuo padrão de 60 espaços para centralizar o conteúdo; em janelas mais estreitas a interface pode quebrar linha e ficar desalinhada.

## 🚀 Compilação e execução

Clone o repositório e compile todos os arquivos `.c`:

```bash
git clone <url-do-repositorio>
cd <nome-da-pasta>

gcc *.c -o codigo_secreto
./codigo_secreto
```

Se quiser ativar avisos do compilador:

```bash
gcc -Wall -Wextra *.c -o codigo_secreto
```

## 📋 Menu principal

| Tecla | Ação |
|:-----:|------|
| **N** | Novo jogo |
| **C** | Carregar jogo salvo |
| **S** | Salvar jogo em andamento |
| **R** | Exibir ranking |
| **A** | Ajuda |
| **X** | Sair (oferece salvar caso haja partida em andamento) |

A entrada do menu aceita letras minúsculas e espaços antes da letra (por exemplo, `  n`), e rejeita entradas com mais de um caractere.

## 💾 Sistema de salvamento

As partidas são salvas em arquivos de texto com extensão **`.cor`**, na pasta onde o programa é executado. Ao salvar ou carregar, basta informar o nome **sem a extensão** (limite de 99 caracteres).

Formato do arquivo:

```
<nome do jogador>
<nível>
<sequência secreta, números separados por espaço>
<quantidade de tentativas já feitas>
<tentativa 1>
<tentativa 2>
...
```

Exemplo (nível Fácil, duas tentativas realizadas):

```
Maria
1
3 1 4 4 
2
1 2 3 4 
3 3 4 1 
```

Ao carregar, o jogo reexibe todas as tentativas anteriores com seus gabaritos e continua de onde parou.

## 🏆 Sistema de ranking

- Salvo em **`ranking.rnk`**, um arquivo **binário** com registros da struct `Ranking` (nome, nível e tentativas).
- Entram no ranking apenas jogadores que **vencem** a partida.
- **Critério de ordenação:**
  1. Menor número de tentativas utilizadas;
  2. Em caso de empate, o **maior nível** fica na frente.
- A tela de ranking exibe as **10 melhores** posições.
- Ao vencer, o jogador é informado da posição conquistada (ou se ficou fora do top 10).

## 🗂️ Estrutura do projeto

```
.
├── main.c                 # Ponto de entrada: seed aleatória, título e loop do menu
├── tpPuca.h               # Structs (Jogador, Ranking, Partida), constantes e protótipos
├── cores.h                # Macros de cores ANSI e caracteres de tabela Unicode
├── funcoesMenu.c          # Menu, novo jogo, salvar, carregar, ranking, ajuda e sair
├── funcaoJogo.c           # Laço principal da partida e telas de vitória/derrota
├── funcoesSequencia.c     # Geração da sequência, comparação, embaralhamento e leitura
├── funcoesRanking.c       # Gravação e ordenação do ranking
└── funcoesImpressao.c     # Funções de interface: caixas, tabelas, recuos e título
```

### Principais estruturas

```c
typedef struct {
    char nome[50];
    int nivel;
    int tentativas;
} Jogador;

typedef struct {
    char nome[51];
    int nivel;
    int tentativas;
} Ranking;

typedef struct {
    Jogador player;
    int qtdCores;
    int *sequenciaSecreta;
    int **sequenciaJogador;
    int tentativaAtual;
} Partida;
```

A struct `Partida` concentra todo o estado do jogo em andamento, o que facilita salvar, carregar e retomar partidas.

## 📚 Conceitos de programação aplicados

Por ser um trabalho de Introdução à Programação, o projeto reúne boa parte dos tópicos vistos no semestre:

- **Structs** e passagem de structs por ponteiro;
- **Alocação dinâmica de memória** (`malloc`/`free`), incluindo **matriz dinâmica** (`int **`) para guardar as tentativas;
- **Vetores** e **strings** (`strlen`, `strcspn`, `strcmp`, `strcpy`);
- **Manipulação de arquivos** de texto (`fprintf`/`fscanf`) e **binários** (`fread`/`fwrite`);
- **Modularização** em vários arquivos `.c` e `.h`;
- **Validação de entrada** e tratamento de buffer (`scanf`, `fgets`, `getchar`);
- **Algoritmos de ordenação** (ranking) e **embaralhamento** (Fisher-Yates);
- **Números pseudoaleatórios** (`rand`/`srand`);
- **Macros do pré-processador** para cores e caracteres de tabela.

## ⚠️ Limitações conhecidas e melhorias futuras

Por se tratar de um projeto do primeiro semestre, há pontos que ficam como oportunidades de evolução:

- [ ] Suporte nativo a **Windows** (substituir `system("clear")` e `usleep`).
- [ ] Layout **responsivo** à largura do terminal, em vez de recuo fixo de 60 espaços.
- [ ] Cor 6 em **laranja de verdade** (usando cores ANSI de 256 cores).
- [ ] Verificar o retorno de `fscanf` e de `malloc` para detectar **arquivos de salvamento corrompidos**.
- [ ] Liberação completa de memória ao sair do jogo com partida em andamento.
- [ ] Consolidar trechos de código repetidos (impressão de sequências coloridas) em funções reutilizáveis.
- [ ] Opção de **dica** ou de **desfazer** a última jogada.
- [ ] Ranking separado por nível.
- [ ] Testes automatizados para `comparaSequencias`.

## 👤 Autor

**Miguel Marques Silva Gomes**
Estudante de Computação, Universidade Federal de Ouro Preto (UFOP)
Trabalho prático da disciplina de Introdução à Programação, 1º semestre.

---

<p align="center">Feito com ☕ e muitos <code>printf</code>s durante o primeiro semestre na UFOP.</p>