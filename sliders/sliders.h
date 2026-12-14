#ifndef SLIDERS_H

#define SLIDERS_H

#include "../bitboard/bitboard.h"

#include <stdlib.h>

#include <string.h>

#include <stdio.h>

void initialise_slider_attacks();

// u64 generate_random_u64_number();

u64 get_bishop_attacks(Square square, u64 occupancy);

u64 get_rook_attacks(Square square, u64 occupancy);

u64 get_queen_attacks(Square square, u64 occupancy);

#endif