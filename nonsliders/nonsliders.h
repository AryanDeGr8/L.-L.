#ifndef NONSLIDERS_H

#define NONSLIDERS_H

#include "../bitboard/bitboard.h"

u64 pawn_quiet_moves(Square s, Side side);

u64 pawn_attacks(Square s, Side side);

u64 king_attacks(Square s);

u64 knight_attacks(Square s);

#endif