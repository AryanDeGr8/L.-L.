#ifndef FEN_H

#define FEN_H

#include <string.h>

#include <stdio.h>

#include "../bitboard/bitboard.h"

#include "../board/board.h"

void read_fen(Board *board, char *fen);

void read_fen_strtok(Board *board, char *fen);

void set_board_pieces(Board *board, char *piece_str);

void set_board_side(Board *board, char *side_str);

void set_board_enpassant_square(Board *board, char *enpassant_str);

void set_board_castling_rights(Board *board, char *castling_str);

void set_board_halfmove_clock(Board *board, char *halfmove_clock_str);

void set_board_fullmove_counter(Board *board, char *fullmove_counter_str);

#endif