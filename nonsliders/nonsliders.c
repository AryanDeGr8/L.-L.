#include "nonsliders.h"

u64 generate_pawn_quiet_moves(Square square, Side side)
{
    u64 bitboard = set_bit(0x0000000000000000ULL, square);
    u64 moves = 0x0000000000000000ULL;
    if (side == WHITE)
    {
        moves |= (bitboard << 8);
        if (bitboard & FIRST_AND_SECOND_RANK & ~FIRST_RANK)
        {
            moves |= (bitboard << 16);
        }
    }
    else if (side == BLACK)
    {
        moves |= (bitboard >> 8);
        if (bitboard & SEVENTH_AND_EIGHTH_RANK & ~EIGHTH_RANK)
        {
            moves |= (bitboard >> 16);
        }
    }
    else
    {
        perror("Invalid Side Provided!");
    }

    return moves;
}

u64 generate_pawn_attacks(Square square, Side side)
{
    u64 bitboard = set_bit(0x0000000000000000ULL, square);
    u64 attacks = 0x0000000000000000ULL;
    if (side == WHITE)
    {
        if (bitboard & ~A_FILE)
        {
            attacks |= (bitboard << 9);
        }

        if (bitboard & ~H_FILE)
        {
            attacks |= (bitboard << 7);
        }
    }
    else if (side == BLACK)
    {
        if (bitboard & ~A_FILE)
        {
            attacks |= (bitboard >> 7);
        }

        if (bitboard & ~H_FILE)
        {
            attacks |= (bitboard >> 9);
        }
    }
    else
    {
        perror("Invalid Side Provided!");
    }

    return attacks;
}

u64 generate_king_attacks(Square square)
{
    u64 bitboard = set_bit(0x0000000000000000ULL, square);
    u64 attacks = 0x0000000000000000ULL;

    attacks |= (bitboard >> 8) | (bitboard << 8);

    if (bitboard & ~A_FILE)
    {
        attacks |= (bitboard << 1) | (bitboard << 9) | (bitboard >> 7);
    }

    if (bitboard & ~H_FILE)
    {
        attacks |= (bitboard >> 1) | (bitboard >> 9) | (bitboard << 7);
    }

    return attacks;
}

u64 generate_knight_attacks(Square square)
{
    u64 bitboard = set_bit(0x0000000000000000ULL, square);
    u64 attacks = 0x0000000000000000ULL;

    if (bitboard & ~A_AND_B_FILE)
    {
        attacks |= (bitboard << 10) | (bitboard >> 6);
    }

    if (bitboard & ~G_AND_H_FILE)
    {
        attacks |= (bitboard << 6) | (bitboard >> 10);
    }

    if (bitboard & ~A_FILE)
    {
        attacks |= (bitboard << 17) | (bitboard >> 15);
    }

    if (bitboard & ~H_FILE)
    {
        attacks |= (bitboard << 15) | (bitboard >> 17);
    }

    return attacks;
}

// These were the attack patterns generated using the generate_king_attacks function
u64 king_attacks_array[] = {
    0x302ULL,
    0x705ULL,
    0xe0aULL,
    0x1c14ULL,
    0x3828ULL,
    0x7050ULL,
    0xe0a0ULL,
    0xc040ULL,
    0x30203ULL,
    0x70507ULL,
    0xe0a0eULL,
    0x1c141cULL,
    0x382838ULL,
    0x705070ULL,
    0xe0a0e0ULL,
    0xc040c0ULL,
    0x3020300ULL,
    0x7050700ULL,
    0xe0a0e00ULL,
    0x1c141c00ULL,
    0x38283800ULL,
    0x70507000ULL,
    0xe0a0e000ULL,
    0xc040c000ULL,
    0x302030000ULL,
    0x705070000ULL,
    0xe0a0e0000ULL,
    0x1c141c0000ULL,
    0x3828380000ULL,
    0x7050700000ULL,
    0xe0a0e00000ULL,
    0xc040c00000ULL,
    0x30203000000ULL,
    0x70507000000ULL,
    0xe0a0e000000ULL,
    0x1c141c000000ULL,
    0x382838000000ULL,
    0x705070000000ULL,
    0xe0a0e0000000ULL,
    0xc040c0000000ULL,
    0x3020300000000ULL,
    0x7050700000000ULL,
    0xe0a0e00000000ULL,
    0x1c141c00000000ULL,
    0x38283800000000ULL,
    0x70507000000000ULL,
    0xe0a0e000000000ULL,
    0xc040c000000000ULL,
    0x302030000000000ULL,
    0x705070000000000ULL,
    0xe0a0e0000000000ULL,
    0x1c141c0000000000ULL,
    0x3828380000000000ULL,
    0x7050700000000000ULL,
    0xe0a0e00000000000ULL,
    0xc040c00000000000ULL,
    0x203000000000000ULL,
    0x507000000000000ULL,
    0xa0e000000000000ULL,
    0x141c000000000000ULL,
    0x2838000000000000ULL,
    0x5070000000000000ULL,
    0xa0e0000000000000ULL,
    0x40c0000000000000ULL,
};

// These were the attack patterns generated using the generate_knight_attacks function
u64 knight_attacks_array[] = {
    0x20400ULL,
    0x50800ULL,
    0xa1100ULL,
    0x142200ULL,
    0x284400ULL,
    0x508800ULL,
    0xa01000ULL,
    0x402000ULL,
    0x2040004ULL,
    0x5080008ULL,
    0xa110011ULL,
    0x14220022ULL,
    0x28440044ULL,
    0x50880088ULL,
    0xa0100010ULL,
    0x40200020ULL,
    0x204000402ULL,
    0x508000805ULL,
    0xa1100110aULL,
    0x1422002214ULL,
    0x2844004428ULL,
    0x5088008850ULL,
    0xa0100010a0ULL,
    0x4020002040ULL,
    0x20400040200ULL,
    0x50800080500ULL,
    0xa1100110a00ULL,
    0x142200221400ULL,
    0x284400442800ULL,
    0x508800885000ULL,
    0xa0100010a000ULL,
    0x402000204000ULL,
    0x2040004020000ULL,
    0x5080008050000ULL,
    0xa1100110a0000ULL,
    0x14220022140000ULL,
    0x28440044280000ULL,
    0x50880088500000ULL,
    0xa0100010a00000ULL,
    0x40200020400000ULL,
    0x204000402000000ULL,
    0x508000805000000ULL,
    0xa1100110a000000ULL,
    0x1422002214000000ULL,
    0x2844004428000000ULL,
    0x5088008850000000ULL,
    0xa0100010a0000000ULL,
    0x4020002040000000ULL,
    0x400040200000000ULL,
    0x800080500000000ULL,
    0x1100110a00000000ULL,
    0x2200221400000000ULL,
    0x4400442800000000ULL,
    0x8800885000000000ULL,
    0x100010a000000000ULL,
    0x2000204000000000ULL,
    0x4020000000000ULL,
    0x8050000000000ULL,
    0x110a0000000000ULL,
    0x22140000000000ULL,
    0x44280000000000ULL,
    0x88500000000000ULL,
    0x10a00000000000ULL,
    0x20400000000000ULL,

};

// These were the attack patterns generated using the generate_pawn_quiet_moves function
u64 pawn_quiet_moves_array[] = {
    0x100ULL,
    0x200ULL,
    0x400ULL,
    0x800ULL,
    0x1000ULL,
    0x2000ULL,
    0x4000ULL,
    0x8000ULL,
    0x1010000ULL,
    0x2020000ULL,
    0x4040000ULL,
    0x8080000ULL,
    0x10100000ULL,
    0x20200000ULL,
    0x40400000ULL,
    0x80800000ULL,
    0x1000000ULL,
    0x2000000ULL,
    0x4000000ULL,
    0x8000000ULL,
    0x10000000ULL,
    0x20000000ULL,
    0x40000000ULL,
    0x80000000ULL,
    0x100000000ULL,
    0x200000000ULL,
    0x400000000ULL,
    0x800000000ULL,
    0x1000000000ULL,
    0x2000000000ULL,
    0x4000000000ULL,
    0x8000000000ULL,
    0x10000000000ULL,
    0x20000000000ULL,
    0x40000000000ULL,
    0x80000000000ULL,
    0x100000000000ULL,
    0x200000000000ULL,
    0x400000000000ULL,
    0x800000000000ULL,
    0x1000000000000ULL,
    0x2000000000000ULL,
    0x4000000000000ULL,
    0x8000000000000ULL,
    0x10000000000000ULL,
    0x20000000000000ULL,
    0x40000000000000ULL,
    0x80000000000000ULL,
    0x100000000000000ULL,
    0x200000000000000ULL,
    0x400000000000000ULL,
    0x800000000000000ULL,
    0x1000000000000000ULL,
    0x2000000000000000ULL,
    0x4000000000000000ULL,
    0x8000000000000000ULL,
    0x0ULL,
    0x0ULL,
    0x0ULL,
    0x0ULL,
    0x0ULL,
    0x0ULL,
    0x0ULL,
    0x0ULL,
    0x0ULL,
    0x0ULL,
    0x0ULL,
    0x0ULL,
    0x0ULL,
    0x0ULL,
    0x0ULL,
    0x0ULL,
    0x1ULL,
    0x2ULL,
    0x4ULL,
    0x8ULL,
    0x10ULL,
    0x20ULL,
    0x40ULL,
    0x80ULL,
    0x100ULL,
    0x200ULL,
    0x400ULL,
    0x800ULL,
    0x1000ULL,
    0x2000ULL,
    0x4000ULL,
    0x8000ULL,
    0x10000ULL,
    0x20000ULL,
    0x40000ULL,
    0x80000ULL,
    0x100000ULL,
    0x200000ULL,
    0x400000ULL,
    0x800000ULL,
    0x1000000ULL,
    0x2000000ULL,
    0x4000000ULL,
    0x8000000ULL,
    0x10000000ULL,
    0x20000000ULL,
    0x40000000ULL,
    0x80000000ULL,
    0x100000000ULL,
    0x200000000ULL,
    0x400000000ULL,
    0x800000000ULL,
    0x1000000000ULL,
    0x2000000000ULL,
    0x4000000000ULL,
    0x8000000000ULL,
    0x10100000000ULL,
    0x20200000000ULL,
    0x40400000000ULL,
    0x80800000000ULL,
    0x101000000000ULL,
    0x202000000000ULL,
    0x404000000000ULL,
    0x808000000000ULL,
    0x1000000000000ULL,
    0x2000000000000ULL,
    0x4000000000000ULL,
    0x8000000000000ULL,
    0x10000000000000ULL,
    0x20000000000000ULL,
    0x40000000000000ULL,
    0x80000000000000ULL,
};

// These were the attack patterns generated using the generate_pawn_attacks function
u64 pawn_attacks_array[] = {

    0x200ULL,
    0x500ULL,
    0xa00ULL,
    0x1400ULL,
    0x2800ULL,
    0x5000ULL,
    0xa000ULL,
    0x4000ULL,
    0x20000ULL,
    0x50000ULL,
    0xa0000ULL,
    0x140000ULL,
    0x280000ULL,
    0x500000ULL,
    0xa00000ULL,
    0x400000ULL,
    0x2000000ULL,
    0x5000000ULL,
    0xa000000ULL,
    0x14000000ULL,
    0x28000000ULL,
    0x50000000ULL,
    0xa0000000ULL,
    0x40000000ULL,
    0x200000000ULL,
    0x500000000ULL,
    0xa00000000ULL,
    0x1400000000ULL,
    0x2800000000ULL,
    0x5000000000ULL,
    0xa000000000ULL,
    0x4000000000ULL,
    0x20000000000ULL,
    0x50000000000ULL,
    0xa0000000000ULL,
    0x140000000000ULL,
    0x280000000000ULL,
    0x500000000000ULL,
    0xa00000000000ULL,
    0x400000000000ULL,
    0x2000000000000ULL,
    0x5000000000000ULL,
    0xa000000000000ULL,
    0x14000000000000ULL,
    0x28000000000000ULL,
    0x50000000000000ULL,
    0xa0000000000000ULL,
    0x40000000000000ULL,
    0x200000000000000ULL,
    0x500000000000000ULL,
    0xa00000000000000ULL,
    0x1400000000000000ULL,
    0x2800000000000000ULL,
    0x5000000000000000ULL,
    0xa000000000000000ULL,
    0x4000000000000000ULL,
    0x0ULL,
    0x0ULL,
    0x0ULL,
    0x0ULL,
    0x0ULL,
    0x0ULL,
    0x0ULL,
    0x0ULL,
    0x0ULL,
    0x0ULL,
    0x0ULL,
    0x0ULL,
    0x0ULL,
    0x0ULL,
    0x0ULL,
    0x0ULL,
    0x2ULL,
    0x5ULL,
    0xaULL,
    0x14ULL,
    0x28ULL,
    0x50ULL,
    0xa0ULL,
    0x40ULL,
    0x200ULL,
    0x500ULL,
    0xa00ULL,
    0x1400ULL,
    0x2800ULL,
    0x5000ULL,
    0xa000ULL,
    0x4000ULL,
    0x20000ULL,
    0x50000ULL,
    0xa0000ULL,
    0x140000ULL,
    0x280000ULL,
    0x500000ULL,
    0xa00000ULL,
    0x400000ULL,
    0x2000000ULL,
    0x5000000ULL,
    0xa000000ULL,
    0x14000000ULL,
    0x28000000ULL,
    0x50000000ULL,
    0xa0000000ULL,
    0x40000000ULL,
    0x200000000ULL,
    0x500000000ULL,
    0xa00000000ULL,
    0x1400000000ULL,
    0x2800000000ULL,
    0x5000000000ULL,
    0xa000000000ULL,
    0x4000000000ULL,
    0x20000000000ULL,
    0x50000000000ULL,
    0xa0000000000ULL,
    0x140000000000ULL,
    0x280000000000ULL,
    0x500000000000ULL,
    0xa00000000000ULL,
    0x400000000000ULL,
    0x2000000000000ULL,
    0x5000000000000ULL,
    0xa000000000000ULL,
    0x14000000000000ULL,
    0x28000000000000ULL,
    0x50000000000000ULL,
    0xa0000000000000ULL,
    0x40000000000000ULL,
};

u64 king_attacks(Square s)
{
    return king_attacks_array[s];
}

u64 knight_attacks(Square s)
{
    return knight_attacks_array[s];
}

u64 pawn_quiet_moves(Square s, Side side)
{
    return pawn_quiet_moves_array[s + 64 * side];
}

u64 pawn_attacks(Square s, Side side)
{
    return pawn_attacks_array[s + 64 * side];
}