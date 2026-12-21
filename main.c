#include <stdio.h>
#include "sliders/sliders.h"
#include "board/board.h"
#include "fen/fen.h"
#include "move/move.h"
#include <string.h>

int main()
{
    printf("This shall be my very own Chess Engine.\nNamed after Lelouch Lamperouge from Code Geass - Lelouch of the Rebellion.\n");
    initialise_slider_attacks();

    Board board = {0};

    char fen[] = "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBrPPP/R3K2R w KQkq - 0 0";
    read_fen(&board, fen);

    print_board(&board);

    int move_fail = make_move(&board, encode_move(a1, b1, set_quiet_move_flag()));

    print_board(&board);

    printf("The move was%s successful!\n", move_fail ? " not" : "");

    return 0;
}