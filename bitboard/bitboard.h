#ifndef BITBOARD_H

#include <stdio.h>

#define BITBOARD_H

#define u64 unsigned long long

#define get_bit(bitboard, square) ((bitboard) & (1ULL << (square)))

#define set_bit(bitboard, square) ((bitboard) | (1ULL << (square)))

#define pop_bit(bitboard, square) ((bitboard) & ~(1ULL << (square)))

#define get_lsb_index(bitboard) (count_bits((~(bitboard)) & (bitboard - 1)))

#define EMPTY_BITBOARD 0x0ULL

#define FIRST_RANK 0x00000000000000FFULL

#define EIGHTH_RANK 0xFF00000000000000ULL

#define FIRST_AND_SECOND_RANK 0x000000000000FFFFULL

#define SEVENTH_AND_EIGHTH_RANK 0xFFFF000000000000ULL

#define A_FILE 0x8080808080808080ULL

#define H_FILE 0x0101010101010101ULL

#define A_AND_B_FILE 0xC0C0C0C0C0C0C0C0ULL

#define G_AND_H_FILE 0x0303030303030303ULL

typedef enum
{
    h1,
    g1,
    f1,
    e1,
    d1,
    c1,
    b1,
    a1,
    h2,
    g2,
    f2,
    e2,
    d2,
    c2,
    b2,
    a2,
    h3,
    g3,
    f3,
    e3,
    d3,
    c3,
    b3,
    a3,
    h4,
    g4,
    f4,
    e4,
    d4,
    c4,
    b4,
    a4,
    h5,
    g5,
    f5,
    e5,
    d5,
    c5,
    b5,
    a5,
    h6,
    g6,
    f6,
    e6,
    d6,
    c6,
    b6,
    a6,
    h7,
    g7,
    f7,
    e7,
    d7,
    c7,
    b7,
    a7,
    h8,
    g8,
    f8,
    e8,
    d8,
    c8,
    b8,
    a8,
    NO_SQUARE,
} Square;

typedef enum
{
    WHITE,
    BLACK,
    BOTH,
} Side;

typedef enum
{
    P,
    N,
    B,
    R,
    Q,
    K,
    p,
    n,
    b,
    r,
    q,
    k,
    NO_PIECE,
} Piece;

typedef enum
{
    WHITE_KINGSIDE = 8,
    WHITE_QUEENSIDE = 4,
    BLACK_KINGSIDE = 2,
    BLACK_QUEENSIDE = 1,
} CastlingMask;

void print_bitboard(u64 bitboard);

char *convert_square_to_str(Square square);

int count_bits(u64 bitboard);

#endif
