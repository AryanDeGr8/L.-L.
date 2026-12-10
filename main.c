#include <stdio.h>
#include "bitboard/bitboard.h"
#include "uci/uci.h"
#include "nonsliders/nonsliders.h"
#include "sliders/sliders.h"

int main(int argc, char **argv)
{
    printf("This shall be my very own Chess Engine.\nInspired by Lelouch Lamperouge from Code Geass - Lelouch of the Rebellion.\n");
    initialise_slider_attacks();

    u64 random_bb = generate_random_u64_number();

    for (Square square = h1; square < NO_SQUARE; square++)
    {
        print_bitboard(random_bb);
        print_bitboard(get_queen_attacks(square, random_bb));
        getc(stdin);
    }

    return 0;
}