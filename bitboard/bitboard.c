#include "bitboard.h"

void print_bitboard(u64 bitboard)
{
    printf("\n");
    u64 mask = 0b1000000000000000000000000000000000000000000000000000000000000000ULL;
    for (int rank = 0; rank < 8; rank++)
    {

        for (int file = 0; file < 8; file++)
        {
            int square = rank * 8 + file;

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
