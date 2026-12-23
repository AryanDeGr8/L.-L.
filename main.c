#include <stdio.h>
#include "sliders/sliders.h"
#include "board/board.h"
#include "fen/fen.h"
#include "move/move.h"
#include "bitboard/bitboard.h"
#include <string.h>

int main()
{
    printf("This shall be my very own Chess Engine.\nNamed after Lelouch Lamperouge from Code Geass - Lelouch of the Rebellion.\n");
    initialise_slider_attacks();

    Board board = {0};

    // char fen[] = "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBrPPP/R3K2R w KQkq - 0 0";
    char fen[] = PERFT_POSITION_2;

    read_fen(&board, fen);

    // print_board(&board);

    // for (int i = 0; i < 64; i++)
    // {
    //     print_bitboard(pawn_attacks(i, BLACK));
    //     getc(stdin);
    // }

    for (int i = 0; i < 8; i++)
    {
        printf("%lld\n", perft(&board, i));
    }

    // make_move(&board, encode_move(e5, g6, set_capture_flag()));
    // make_move(&board, encode_move(b6, c8, set_quiet_move_flag()));
    // make_move(&board, encode_move(g6, h8, set_capture_flag()));

    // print_board(&board);

    // splitperft(&board, 4);

    return 0;
}