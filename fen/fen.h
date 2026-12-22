#ifndef FEN_H

#define FEN_H

#include <string.h>

#include <stdio.h>

#include "../bitboard/bitboard.h"

#include "../board/board.h"

#define START_POSITION "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"

void read_fen(Board *board, char fen[]);

#endif