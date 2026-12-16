#include "move.h"

static const int FROM_MASK = 0x3FU;
static const int TO_MASK = 0xFC0U;
static const int FLAG_MASK = 0xF000U;

static const uint8_t QUIET_MOVE_MASK = 0U;
static const uint8_t DOUBLE_PAWN_PUSH_MASK = 1U;
static const uint8_t KING_CASTLE_MASK = 2U;
static const uint8_t QUEEN_CASTLE_MASK = 3U;
static const uint8_t CAPTURE_MASK = 4U;
static const uint8_t EN_PASSANT_MASK = 5U;

static const uint8_t KNIGHT_PROMOTION_MASK = 8U;
static const uint8_t BISHOP_PROMOTION_MASK = 9U;
static const uint8_t ROOK_PROMOTION_MASK = 10U;
static const uint8_t QUEEN_PROMOTION_MASK = 11U;

Square get_to(Move move)
{
    return (move & TO_MASK) >> 6;
}

Square get_from(Move move)
{
    return (move & FROM_MASK);
}

uint8_t get_flags(Move move)
{
    return (move & FLAG_MASK) >> 12;
}

uint8_t is_castle(Move move)
{
    uint8_t flags = get_flags(move);
    if ((flags == KING_CASTLE_MASK) || (flags == QUEEN_CASTLE_MASK))
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

uint8_t get_promoted_piece_mask(Move move)
{

    uint8_t piece_mask = (get_flags(move) & 11U);

    if (piece_mask <= QUEEN_PROMOTION_MASK && piece_mask >= KNIGHT_PROMOTION_MASK)
    {
        return piece_mask;
    }
    else
    {
        return 0U;
    }
}

uint8_t is_capture(Move move)
{
    return (get_flags(move) & CAPTURE_MASK) ? 1 : 0;
}

uint8_t is_enpassant(Move move)
{
    return (get_flags(move) == EN_PASSANT_MASK) ? 1 : 0;
}

uint8_t is_quiet_move(Move move)
{
    return (get_flags(move) == QUIET_MOVE_MASK) ? 1 : 0;
}

uint8_t is_double_pawn_push(Move move)
{
    return (get_flags(move) == DOUBLE_PAWN_PUSH_MASK) ? 1 : 0;
}

Move encode_move(Square to, Square from, uint8_t flags)
{
    return (Move)((flags << 12) | (to << 6) | from);
}

uint8_t set_promotion_flag(Piece piece, uint8_t is_capture)
{
    if (piece == Q || piece == q)
    {
        return is_capture ? (CAPTURE_MASK | QUEEN_PROMOTION_MASK) : QUEEN_PROMOTION_MASK;
    }
    else if (piece == R || piece == r)
    {
        return is_capture ? (CAPTURE_MASK | ROOK_PROMOTION_MASK) : ROOK_PROMOTION_MASK;
    }
    else if (piece == B || piece == b)
    {
        return is_capture ? (CAPTURE_MASK | BISHOP_PROMOTION_MASK) : BISHOP_PROMOTION_MASK;
    }
    else if (piece == N || piece == n)
    {
        return is_capture ? (CAPTURE_MASK | KNIGHT_PROMOTION_MASK) : KNIGHT_PROMOTION_MASK;
    }
    else
    {
        return 0U;
    }
}

uint8_t set_castle_flag(uint8_t is_queenside)
{
    return (is_queenside) ? QUEEN_CASTLE_MASK : KING_CASTLE_MASK;
}

uint8_t set_double_pawn_push_flag()
{
    return DOUBLE_PAWN_PUSH_MASK;
}

uint8_t set_quiet_move_flag()
{
    return QUIET_MOVE_MASK;
}

uint8_t set_enpassant_flag()
{
    return EN_PASSANT_MASK;
}

uint8_t set_capture_flag()
{
    return CAPTURE_MASK;
}
