#include <stdio.h>
#include "sliders/sliders.h"
#include "board/board.h"
#include "fen/fen.h"
#include "move/move.h"
#include "bitboard/bitboard.h"
#include <string.h>
#include "perft/perft.h"

int main()
{
    printf("This shall be my very own Chess Engine.\nNamed after Lelouch Lamperouge from Code Geass - Lelouch of the Rebellion.\n");
    initialise_slider_attacks();

    run_perft_suite();
    return 0;
}