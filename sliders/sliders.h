#ifndef SLIDERS_H

#define SLIDERS_H

#include "../bitboard/bitboard.h"

#include <stdlib.h>

#include <string.h>

#include <stdio.h>

u64 generate_rook_masks(Square square);

u64 generate_bishop_masks(Square square);

u64 generate_rook_relevant_occupancies(Square square, int index);

u64 generate_bishop_relevant_occupancies(Square square, int index);

u64 generate_rook_attacks(Square square, u64 occupancy);

u64 generate_bishop_attacks(Square square, u64 occupancy);

u64 generate_bishop_magic(Square square);

u64 generate_rook_magic(Square square);

#endif