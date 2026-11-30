#include "tpPuca.h"
#include "cores.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

int main()
{
    srand(time(NULL));  //chamada de seed aleatoria para randomização
    tituloMenu();  //chamada unica de titulo colorido, pra n ficar repetitivo
    Partida partida = {0}; //inicializando tudo como zero de uma vez pra evitar erro
    do
    {
        menu(&partida);
    }
    while (1);

    return 0;
}