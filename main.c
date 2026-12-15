#include <stdio.h>
#include "sliders/sliders.h"
#include "board/board.h"
#include "fen/fen.h"
#include <string.h>

int main()
{
    printf("This shall be my very own Chess Engine.\nInspired by Lelouch Lamperouge from Code Geass - Lelouch of the Rebellion.\n");
    initialise_slider_attacks();

    // printf("%d", 'b' == "w" ? 5 : 7);

    // getc(stdin);
    Board board = {0};

    char *fen = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w Kkq h7 53457 23455";
    read_fen_strtok(&board, fen);

    // set_board_pieces(&board, "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR");
    // set_board_castling_rights(&board, "KQkq");
    // set_board_enpassant_square(&board, "a8");
    // set_board_side(&board, "w");
    // set_board_halfmove_clock(&board, "34564");
    // set_board_fullmove_counter(&board, "5464");

    // for (Piece piece = P; piece < NO_PIECE; piece++)
    // {
    //     print_bitboard(board.piece_bitboards[piece]);
    // }

    // for (Side side = WHITE; side < BOTH + 1; side++)
    // {
    //     print_bitboard(board.side_bitboards[side]);
    // }

    // print_board(&board);

    return 0;
}