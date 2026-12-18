#include <stdio.h>
#include "sliders/sliders.h"
#include "board/board.h"
#include "fen/fen.h"
#include "move/move.h"
#include <string.h>

int main()
{
    printf("This shall be my very own Chess Engine.\nNamed after Lelouch Lamperouge from Code Geass - Lelouch of the Rebellion.\n");
    initialise_slider_attacks();

    Board b1 = {0};

    char fen[] = "rnbqkbnr/ppppPppp/8/4R2B/7b/8/PPPPP1PP/RNBQKBNR b KQkq - 0 1";
    read_fen(&b1, fen);

    print_board(&b1);

    printf("The kins %s in check!\n", is_king_in_check(&b1, WHITE) ? "is" : "is not");

    return 0;
}