#ifndef FEN_H

#define FEN_H

#include <string.h>

#include <stdio.h>

#include "../bitboard/bitboard.h"

#include "../board/board.h"

#include "../move/move.h"

#include "../uci/uci.h"

#include "../board/board.h"

#define PERFT_POSITION_1 "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"

#define PERFT_POSITION_2 "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1"

#define PERFT_POSITION_3 "8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1"

#define PERFT_POSITION_4 "r3k2r/Pppp1ppp/1b3nbN/nP6/BBP1P3/q4N2/Pp1P2PP/R2Q1RK1 w kq - 0 1"

#define PERFT_POSITION_5 "rnbq1k1r/pp1Pbppp/2p5/8/2B5/8/PPP1NnPP/RNBQK2R w KQ - 1 8"

#define PERFT_POSITION_6 "r4rk1/1pp1qppp/p1np1n2/2b1p1B1/2B1P1b1/P1NP1N2/1PP1QPPP/R4RK1 w - - 0 10"

void read_fen(Board *board, char fen[]);

void set_up_position(Board *board,
                     char *board_pieces_str,
                     char *side_to_move_str,
                     char *castling_rights_str,
                     char *ep_square_str,
                     char *halfmove_clock_str,
                     char *fullmove_counter_str);

#endif