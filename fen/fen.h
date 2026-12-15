#ifndef FEN_H

#define FEN_H

#include <string.h>

#include <stdio.h>

#include "../bitboard/bitboard.h"

#include "../board/board.h"

void read_fen(Board *board, char fen[]);

#endif