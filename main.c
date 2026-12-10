#include <stdio.h>
#include "bitboard/bitboard.h"
#include "uci/uci.h"
#include "nonsliders/nonsliders.h"
#include "sliders/sliders.h"

int main(int argc, char **argv)
{

    printf("This shall be my very own Chess Engine.\nInspired by Lelouch Lamperouge from Code Geass - Lelouch of the Rebellion.\n");

    for (Square square = 0; square < NO_SQUARE; square++)
    {
        printf("0x%llxULL, \n", generate_bishop_magic(square));
    }

    return 0;
}