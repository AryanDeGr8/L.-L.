#include "bitboard.h"

char *squares_to_str[] = {
    "h1",
    "g1",
    "f1",
    "e1",
    "d1",
    "c1",
    "b1",
    "a1",
    "h2",
    "g2",
    "f2",
    "e2",
    "d2",
    "c2",
    "b2",
    "a2",
    "h3",
    "g3",
    "f3",
    "e3",
    "d3",
    "c3",
    "b3",
    "a3",
    "h4",
    "g4",
    "f4",
    "e4",
    "d4",
    "c4",
    "b4",
    "a4",
    "h5",
    "g5",
    "f5",
    "e5",
    "d5",
    "c5",
    "b5",
    "a5",
    "h6",
    "g6",
    "f6",
    "e6",
    "d6",
    "c6",
    "b6",
    "a6",
    "h7",
    "g7",
    "f7",
    "e7",
    "d7",
    "c7",
    "b7",
    "a7",
    "h8",
    "g8",
    "f8",
    "e8",
    "d8",
    "c8",
    "b8",
    "a8",
};

void print_bitboard(u64 bitboard)
{
    printf("\n");
    u64 mask = 9223372036854775808ULL;

    for (int rank = 0; rank < 8; rank++)
    {

        for (int file = 0; file < 8; file++)
        {

            if (!file)
            {
                printf("%d  ", 8 - rank);
            }

            printf("%d ", (bitboard & mask) ? 1 : 0);

            mask = mask >> 1;
        }

        printf("\n");
    }

    printf("\n");
    printf("   ");
    for (int i = 0; i < 8; i++)
    {
        printf("%c ", 'a' + i);
    }
    printf("\n");
}

int count_bits(u64 bitboard)
{
    int count = 0;
    while (bitboard)
    {
        bitboard &= (bitboard - 1);
        count++;
    }

    return count;
}

char *convert_square_to_str(Square square)
{
    return squares_to_str[square];
}
