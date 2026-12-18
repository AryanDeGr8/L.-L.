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

int make_move(Board *board, Move move)
{
    Square to_square = get_to(move);
    Square from_square = get_from(move);

    Piece piece = board->squares_array[from_square];
    Side side = board->side_to_move;

    u64 from_bb = set_bit(EMPTY_BITBOARD, from_square);
    u64 to_bb = set_bit(EMPTY_BITBOARD, to_square);

    Board old_board = {0};

    memcpy(&old_board, board, sizeof(Board));

    if (piece == NO_PIECE)
    {
        return 1;
    }

    if (!is_enpassant(move) && is_capture(move) && (board->squares_array[to_square] == NO_PIECE))
    {
        return 1;
    }

    if (is_enpassant(move) && (board->enpassant_square != to_square))
    {
        return 1;
    }

    if (is_castle(move) && !(side ? (board->castlilng_rights & (BLACK_KINGSIDE | BLACK_QUEENSIDE)) : (board->castlilng_rights & (WHITE_KINGSIDE | WHITE_QUEENSIDE))))
    {
        return 1;
    }

    switch (piece)
    {
    case P:

        // Quiet Moves

        if (is_enpassant(move))
        {
            // Enpassant Capture
            if ((pawn_attacks(from_square, side) & to_bb) && !get_bit(board->side_bitboards[BOTH], to_square))
            {
            }
        }
        else if (is_double_pawn_push(move))
        {
            // Double Pawn Push
            if ((from_bb & FIRST_AND_SECOND_RANK & ~FIRST_RANK) && ((pawn_quiet_moves(from_square, side)) & ~board->side_bitboards[BOTH]))
            {
            }
        }
        else
        {
            // Single Pawn Push
        }
        if ((from_square == to_square - 8) && !get_bit(board->side_bitboards[BOTH], to_square))
        {
        }
        // if (pawn_quiet_moves(from_square, side) & to_bb &)
        // {
        // }

        // Double Pawn Push
        if ((from_square == to_square - 16) && !get_bit(board->side_bitboards[BOTH], to_square) && !get_bit(board->side_bitboards[BOTH], from_square + 8) && (set_bit(EMPTY_BITBOARD, from_square) & FIRST_AND_SECOND_RANK & ~FIRST_RANK))
        {
        }

        // Enpassant
        if ((to_square == board->enpassant_square) && board)

            // Promotion

            break;
    case N:
        /* code */
        break;
    case B:
        /* code */
        break;
    case R:
        /* code */
        break;
    case Q:
        /* code */
        break;
    case K:
        /* code */
        break;
    case p:
        /* code */
        break;
    case n:
        /* code */
        break;
    case b:
        /* code */
        break;
    case r:
        /* code */
        break;
    case q:
        /* code */
        break;
    case k:
        /* code */
        break;
    }
}

int is_king_in_check(const Board const *board, Side side)
{
    Square king_square = side ? get_lsb_index(board->piece_bitboards[k]) : get_lsb_index(board->piece_bitboards[K]);

    if (get_queen_attacks(king_square, board->side_bitboards[BOTH]) & (side ? board->piece_bitboards[Q] : board->piece_bitboards[q]))
    {
        return 1;
    }

    if (get_rook_attacks(king_square, board->side_bitboards[BOTH]) & (side ? board->piece_bitboards[R] : board->piece_bitboards[r]))
    {
        return 1;
    }

    if (get_bishop_attacks(king_square, board->side_bitboards[BOTH]) & (side ? board->piece_bitboards[B] : board->piece_bitboards[b]))
    {
        return 1;
    }

    if (knight_attacks(king_square) & (side ? board->piece_bitboards[N] : board->piece_bitboards[n]))
    {
        return 1;
    }

    if (pawn_attacks(king_square, side) & (side ? board->piece_bitboards[P] : board->piece_bitboards[p]))
    {
        return 1;
    }

    if (king_attacks(king_square) & (side ? board->piece_bitboards[K] : board->piece_bitboards[k]))
    {
        return 1;
    }

    return 0;
}