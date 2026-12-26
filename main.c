#include <stdio.h>
#include "sliders/sliders.h"
#include "board/board.h"
#include "fen/fen.h"
#include "move/move.h"
#include "bitboard/bitboard.h"
#include <string.h>
#include "perft/perft.h"
#include "uci/uci.h"

int main()
{
    printf("This shall be my very own Chess Engine.\nNamed after Lelouch Lamperouge from Code Geass - Lelouch of the Rebellion.\n");
    initialise_slider_attacks();

    initialise_uci();

    // char random_string[] = "  sdfjsd  sdfs agsd fg d g sdfg  sf g ";
    // const char delim[] = " ";

    // char *token = strtok(random_string, delim);

    // int count = 0;

    // while (token != NULL)
    // {

    //     printf("%s %d %s\n", token, count);

    //     token = strtok(NULL, delim);

    //     count++;
    // }

    return 0;
}