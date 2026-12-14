#include "board.h"

char pieces_to_ascii[13] = {
    'P',
    'N',
    'B',
    'R',
    'Q',
    'K',
    'p',
    'n',
    'b',
    'r',
    'q',
    'k',
    '_',
};

void print_board(const Board *const board)
{
    printf("\n");
    for (int rank = 7; rank >= 0; rank--)
    {

        for (int file = 7; file >= 0; file--)
        {
            int square = rank * 8 + file;

            if (file == 7)
            {
                printf("%d  ", rank + 1);
            }

            printf("%c ", pieces_to_ascii[board->squares_array[square]]);
        }

        printf("\n");
    }

    printf("\n");
    printf("   ");
    for (int i = 0; i < 8; i++)
    {
        printf("%c ", 'a' + i);
    }
    printf("\n\n");

    printf("Side To Move: %s\n", (board->side_to_move == WHITE) ? "White" : "Black");
    printf("Castling Rights: %c%c%c%c\n",
           (board->castlilng_rights & WHITE_KINGSIDE) ? 'K' : '-',
           (board->castlilng_rights & WHITE_QUEENSIDE) ? 'Q' : '-',
           (board->castlilng_rights & BLACK_KINGSIDE) ? 'k' : '-',
           (board->castlilng_rights & BLACK_QUEENSIDE) ? 'q' : '-');

    if (board->enpassant_square == NO_SQUARE)
    {
        printf("Enpassant Square: -\n");
    }
    else
    {
        printf("Enpassant Square: %c%c\n", 'h' - (board->enpassant_square % 8), (board->enpassant_square / 8) + '1');
    }

    printf("Halfmove Clock: %d\n", board->halfmove_clock);
    printf("Fullmove Counter: %d\n", board->fullmove_counter);

    printf("\n");
}