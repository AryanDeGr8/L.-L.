#include <stdio.h>
#include "sliders/sliders.h"
#include "board/board.h"
#include "fen/fen.h"

int main(int argc, char **argv)
{
    printf("This shall be my very own Chess Engine.\nInspired by Lelouch Lamperouge from Code Geass - Lelouch of the Rebellion.\n");
    initialise_slider_attacks();

    Board board = {0};

    read_fen(&board, "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w Kkq h7 53457 23455");

    print_board(&board);

    return 0;
}