#ifndef BOARD_H

#define BOARD_H

#include <stdio.h>

#include "../bitboard/bitboard.h"

typedef struct
{
    Piece squares_array[64];
    u64 piece_bitboards[12];
    u64 side_bitboards[3];
    int castlilng_rights;
    Square enpassant_square;
    int halfmove_clock;
    int fullmove_counter;
    Side side_to_move;
} Board;

void print_board(const Board *const board);

#endif