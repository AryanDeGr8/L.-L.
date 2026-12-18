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

uint8_t is_kingside_castle(Move move)
{
    return (get_flags(move) == KING_CASTLE_MASK) ? 1 : 0;
}

uint8_t is_queenside_castle(Move move)
{
    return (get_flags(move) == KING_CASTLE_MASK) ? 1 : 0;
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

void update_board_squares_with_move(Board *board, Side side, Square from_square, Square to_square, Piece piece, Piece captured_piece)
{
    Side adversary = side ? WHITE : BLACK;

    board->squares_array[from_square] = NO_PIECE;
    board->squares_array[to_square] = piece;

    board->piece_bitboards[piece] = pop_bit(board->piece_bitboards[piece], from_square);
    board->piece_bitboards[piece] = set_bit(board->piece_bitboards[piece], to_square);

    board->side_bitboards[side] = pop_bit(board->side_bitboards[side], from_square);
    board->side_bitboards[side] = set_bit(board->side_bitboards[side], to_square);

    if (captured_piece != NO_PIECE)
    {
        board->piece_bitboards[captured_piece] = pop_bit(board->piece_bitboards[captured_piece], to_square);
        board->side_bitboards[adversary] = pop_bit(board->side_bitboards[adversary], to_square);
    }

    board->side_bitboards[BOTH] = board->side_bitboards[side] | board->side_bitboards[adversary];
}

int make_move(Board *board, Move move)
{
    // Assume move is pseudo legal
    const Square to_square = get_to(move);
    const Square from_square = get_from(move);

    const Piece piece = board->squares_array[from_square];
    const Piece captured_piece = board->squares_array[to_square];
    const Side side = board->side_to_move;

    Board old_board = {0};

    memcpy(&old_board, board, sizeof(Board));

    update_board_squares_with_move(board, side, from_square, to_square, piece, captured_piece);

    uint8_t promoted_piece_mask = get_promoted_piece_mask(move);

    switch (promoted_piece_mask)
    {
    case KNIGHT_PROMOTION_MASK:

        Piece promoted = side ? n : N;
        board->squares_array[to_square] = promoted;

        board->piece_bitboards[promoted] = set_bit(board->piece_bitboards[promoted], to_square);
        board->piece_bitboards[piece] = pop_bit(board->piece_bitboards[piece], to_square);

        break;

    case BISHOP_PROMOTION_MASK:
        promoted = side ? b : B;
        board->squares_array[to_square] = promoted;

        board->piece_bitboards[promoted] = set_bit(board->piece_bitboards[promoted], to_square);
        board->piece_bitboards[piece] = pop_bit(board->piece_bitboards[piece], to_square);

        break;
    case ROOK_PROMOTION_MASK:
        promoted = side ? r : R;
        board->squares_array[to_square] = promoted;

        board->piece_bitboards[promoted] = set_bit(board->piece_bitboards[promoted], to_square);
        board->piece_bitboards[piece] = pop_bit(board->piece_bitboards[piece], to_square);

        break;
    case QUEEN_PROMOTION_MASK:
        promoted = side ? q : Q;
        board->squares_array[to_square] = promoted;

        board->piece_bitboards[promoted] = set_bit(board->piece_bitboards[promoted], to_square);
        board->piece_bitboards[piece] = pop_bit(board->piece_bitboards[piece], to_square);

        break;
    }

    if (is_enpassant(move))
    {
        switch (side)
        {
        case WHITE:
            board->piece_bitboards[p] = pop_bit(board->piece_bitboards[p], to_square - 8);
            board->side_bitboards[BLACK] = pop_bit(board->side_bitboards[BLACK], to_square - 8);

            board->side_bitboards[BOTH] = board->side_bitboards[BLACK] | board->side_bitboards[WHITE];

            break;
        case BLACK:
            board->piece_bitboards[P] = pop_bit(board->piece_bitboards[P], to_square + 8);
            board->side_bitboards[WHITE] = pop_bit(board->side_bitboards[WHITE], to_square + 8);

            board->side_bitboards[BOTH] = board->side_bitboards[BLACK] | board->side_bitboards[WHITE];

            break;
        }
    }

    if (is_castle(move))
    {
        board->castlilng_rights &= (side ? ~(BLACK_KINGSIDE | BLACK_QUEENSIDE) : ~(WHITE_KINGSIDE | WHITE_QUEENSIDE));
    }

    switch (piece)
    {
    case K:
        board->castlilng_rights &= ~(WHITE_KINGSIDE | WHITE_QUEENSIDE);
        break;

    case k:
        board->castlilng_rights &= ~(BLACK_KINGSIDE | BLACK_QUEENSIDE);
        break;

    case R:
        switch (from_square)
        {
        case h1:
            board->castlilng_rights &= ~(WHITE_KINGSIDE);

            break;
        case a1:
            board->castlilng_rights &= ~(WHITE_QUEENSIDE);

            break;
        }
        break;
    case r:
        switch (from_square)
        {
        case h8:
            board->castlilng_rights &= ~(BLACK_KINGSIDE);

            break;
        case a8:
            board->castlilng_rights &= ~(BLACK_QUEENSIDE);

            break;
        }
        break;
    }

    if (is_double_pawn_push(move))
    {
        switch (side)
        {
        case WHITE:
            board->enpassant_square = to_square - 8;
            break;
        case BLACK:
            board->enpassant_square = to_square + 8;
            break;
        }
    }

    if ((piece == P) || (piece == p) || is_capture(move))
    {
        board->halfmove_clock = 0;
    }
    else
    {
        board->halfmove_clock++;
    }

    if (side == BLACK)
    {
        board->fullmove_counter++;
    }

    board->side_to_move = side ? WHITE : BLACK;

    if (is_king_in_check(board, side))
    {
        memcpy(board, &old_board, sizeof(Board));

        return 1;
    }

    return 0;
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