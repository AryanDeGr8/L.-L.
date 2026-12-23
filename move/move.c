#include "move.h"

static const int FROM_MASK = 0x3FU;
static const int TO_MASK = 0xFC0U;
static const int FLAG_MASK = 0xF000U;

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

Move encode_move(Square from, Square to, uint8_t flags)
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

void put_piece(Board *board, Square square, Piece piece)
{
    Side side = (piece >= P && piece <= K) ? WHITE : BLACK;

    board->squares_array[square] = piece;

    board->piece_bitboards[piece] = set_bit(board->piece_bitboards[piece], square);
    board->side_bitboards[side] = set_bit(board->side_bitboards[side], square);

    board->side_bitboards[BOTH] = board->side_bitboards[WHITE] | board->side_bitboards[BLACK];
}

void remove_piece(Board *board, Square square)
{
    Piece piece = board->squares_array[square];

    if (piece == NO_PIECE)
    {
        return;
    }

    Side side = (piece >= P && piece <= K) ? WHITE : BLACK;

    board->squares_array[square] = NO_PIECE;

    board->piece_bitboards[piece] = pop_bit(board->piece_bitboards[piece], square);
    board->side_bitboards[side] = pop_bit(board->side_bitboards[side], square);

    board->side_bitboards[BOTH] = board->side_bitboards[WHITE] | board->side_bitboards[BLACK];
}

void update_board_squares_with_move(Board *board, Square from_square, Square to_square, Piece piece)
{

    remove_piece(board, to_square);
    remove_piece(board, from_square);

    put_piece(board, to_square, piece);
}

int make_move(Board *board, Move move)
{
    // Assume move is pseudo legal
    const Square to_square = get_to(move);
    const Square from_square = get_from(move);

    const Piece piece = board->squares_array[from_square];
    const Side side = board->side_to_move;

    Board old_board = {0};

    memcpy(&old_board, board, sizeof(Board));

    update_board_squares_with_move(board, from_square, to_square, piece);

    uint8_t promoted_piece_mask = get_promoted_piece_mask(move);

    Piece promoted;

    switch (promoted_piece_mask)
    {
    case KNIGHT_PROMOTION_MASK:

        promoted = side ? n : N;

        remove_piece(board, to_square);
        put_piece(board, to_square, promoted);

        break;

    case BISHOP_PROMOTION_MASK:
        promoted = side ? b : B;

        remove_piece(board, to_square);
        put_piece(board, to_square, promoted);

        break;
    case ROOK_PROMOTION_MASK:
        promoted = side ? r : R;

        remove_piece(board, to_square);
        put_piece(board, to_square, promoted);
        break;
    case QUEEN_PROMOTION_MASK:
        promoted = side ? q : Q;

        remove_piece(board, to_square);
        put_piece(board, to_square, promoted);

        break;
    }

    if (is_enpassant(move))
    {
        switch (side)
        {
        case WHITE:

            remove_piece(board, to_square - 8);

            break;
        case BLACK:
            remove_piece(board, to_square + 8);

            break;

        default:
            break;
        }
    }

    if (is_castle(move))
    {
        // move the rook as well
        switch (to_square)
        {
        case g1:

            remove_piece(board, h1);
            put_piece(board, f1, R);
            break;

        case g8:
            remove_piece(board, h8);
            put_piece(board, f8, r);
            break;

        case c1:
            remove_piece(board, a1);
            put_piece(board, d1, R);
            break;
        case c8:
            remove_piece(board, a8);
            put_piece(board, d8, r);
            break;

        default:
            break;
        }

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

        default:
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

        default:
            break;
        }
        break;

    default:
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

        default:
            break;
        }
    }
    else
    {
        board->enpassant_square = NO_SQUARE;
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

int is_square_attacked(const Board *board, Square square, Side our_side)
{
    if (get_queen_attacks(square, board->side_bitboards[BOTH]) & (our_side ? board->piece_bitboards[Q] : board->piece_bitboards[q]))
    {
        return 1;
    }

    if (get_rook_attacks(square, board->side_bitboards[BOTH]) & (our_side ? board->piece_bitboards[R] : board->piece_bitboards[r]))
    {
        return 1;
    }

    if (get_bishop_attacks(square, board->side_bitboards[BOTH]) & (our_side ? board->piece_bitboards[B] : board->piece_bitboards[b]))
    {
        return 1;
    }

    if (knight_attacks(square) & (our_side ? board->piece_bitboards[N] : board->piece_bitboards[n]))
    {
        return 1;
    }

    if (pawn_attacks(square, our_side) & (our_side ? board->piece_bitboards[P] : board->piece_bitboards[p]))
    {
        return 1;
    }

    if (king_attacks(square) & (our_side ? board->piece_bitboards[K] : board->piece_bitboards[k]))
    {
        return 1;
    }

    return 0;
}

int is_king_in_check(const Board *board, Side side)
{
    Square king_square = side ? get_lsb_index(board->piece_bitboards[k]) : get_lsb_index(board->piece_bitboards[K]);

    return is_square_attacked(board, king_square, side);
}

void MoveList_insert(MoveList *move_list, Move move)
{
    if (move_list->count < MAX_MOVES)
    {
        move_list->moves[move_list->count] = move;
        move_list->count++;
    }
    else
    {
        fprintf(stderr, "MoveList_insert: The move list is full!\n");
    }
}

void insert_bishop_moves(Board *board, MoveList *move_list, Square from_square)
{

    Side side = board->side_to_move;
    u64 moves_bitboard = get_bishop_attacks(from_square, board->side_bitboards[BOTH]) & ~board->side_bitboards[side];

    Board temp = {0};

    while (moves_bitboard)
    {
        Square to_square = get_lsb_index(moves_bitboard);

        if (board->squares_array[to_square] != NO_PIECE)
        {

            Move move = encode_move(from_square, to_square, set_capture_flag());

            memcpy(&temp, board, sizeof(Board));

            int fail = make_move(&temp, move);

            if (!fail)
            {
                MoveList_insert(move_list, move);
            }
        }
        else
        {

            Move move = encode_move(from_square, to_square, set_quiet_move_flag());

            memcpy(&temp, board, sizeof(Board));

            int fail = make_move(&temp, move);

            if (!fail)
            {
                MoveList_insert(move_list, move);
            }
        }
        moves_bitboard = pop_bit(moves_bitboard, to_square);
    }
}

void insert_rook_moves(Board *board, MoveList *move_list, Square from_square)
{

    Side side = board->side_to_move;
    u64 moves_bitboard = get_rook_attacks(from_square, board->side_bitboards[BOTH]) & ~board->side_bitboards[side];

    Board temp = {0};

    while (moves_bitboard)
    {
        Square to_square = get_lsb_index(moves_bitboard);

        if (board->squares_array[to_square] != NO_PIECE)
        {

            Move move = encode_move(from_square, to_square, set_capture_flag());

            memcpy(&temp, board, sizeof(Board));

            int fail = make_move(&temp, move);

            if (!fail)
            {
                MoveList_insert(move_list, move);
            }
        }
        else
        {

            Move move = encode_move(from_square, to_square, set_quiet_move_flag());

            memcpy(&temp, board, sizeof(Board));

            int fail = make_move(&temp, move);

            if (!fail)
            {
                MoveList_insert(move_list, move);
            }
        }
        moves_bitboard = pop_bit(moves_bitboard, to_square);
    }
}

void insert_queen_moves(Board *board, MoveList *move_list, Square from_square)
{

    Side side = board->side_to_move;
    u64 moves_bitboard = get_queen_attacks(from_square, board->side_bitboards[BOTH]) & ~board->side_bitboards[side];

    Board temp = {0};

    while (moves_bitboard)
    {
        Square to_square = get_lsb_index(moves_bitboard);

        if (board->squares_array[to_square] != NO_PIECE)
        {

            Move move = encode_move(from_square, to_square, set_capture_flag());

            memcpy(&temp, board, sizeof(Board));

            int fail = make_move(&temp, move);

            if (!fail)
            {
                MoveList_insert(move_list, move);
            }
        }
        else
        {

            Move move = encode_move(from_square, to_square, set_quiet_move_flag());

            memcpy(&temp, board, sizeof(Board));

            int fail = make_move(&temp, move);

            if (!fail)
            {
                MoveList_insert(move_list, move);
            }
        }
        moves_bitboard = pop_bit(moves_bitboard, to_square);
    }
}

void insert_knight_moves(Board *board, MoveList *move_list, Square from_square)
{
    Side side = board->side_to_move;
    u64 moves_bitboard = knight_attacks(from_square) & ~board->side_bitboards[side];

    Board temp = {0};

    while (moves_bitboard)
    {
        Square to_square = get_lsb_index(moves_bitboard);

        if (board->squares_array[to_square] != NO_PIECE)
        {

            Move move = encode_move(from_square, to_square, set_capture_flag());

            memcpy(&temp, board, sizeof(Board));

            int fail = make_move(&temp, move);

            if (!fail)
            {
                MoveList_insert(move_list, move);
            }
        }
        else
        {

            Move move = encode_move(from_square, to_square, set_quiet_move_flag());

            memcpy(&temp, board, sizeof(Board));

            int fail = make_move(&temp, move);

            if (!fail)
            {
                MoveList_insert(move_list, move);
            }
        }
        moves_bitboard = pop_bit(moves_bitboard, to_square);
    }
}

void insert_king_attacks(Board *board, MoveList *move_list, Square from_square)
{

    Side side = board->side_to_move;
    u64 moves_bitboard = king_attacks(from_square) & ~board->side_bitboards[side];

    Board temp = {0};

    while (moves_bitboard)
    {
        Square to_square = get_lsb_index(moves_bitboard);

        if (board->squares_array[to_square] != NO_PIECE)
        {

            Move move = encode_move(from_square, to_square, set_capture_flag());

            memcpy(&temp, board, sizeof(Board));

            int fail = make_move(&temp, move);

            if (!fail)
            {
                MoveList_insert(move_list, move);
            }
        }
        else
        {

            Move move = encode_move(from_square, to_square, set_quiet_move_flag());

            memcpy(&temp, board, sizeof(Board));

            int fail = make_move(&temp, move);

            if (!fail)
            {
                MoveList_insert(move_list, move);
            }
        }
        moves_bitboard = pop_bit(moves_bitboard, to_square);
    }
}

void insert_king_castles(Board *board, MoveList *move_list, Square from_square)
{
    Side side = board->side_to_move;

    switch (side)
    {
    case WHITE:

        if ((board->castlilng_rights & WHITE_KINGSIDE) && !is_king_in_check(board, WHITE) && !(is_square_attacked(board, f1, WHITE)) && !is_square_attacked(board, g1, WHITE) && (from_square == e1) && (board->squares_array[f1] == NO_PIECE) && (board->squares_array[g1] == NO_PIECE) && (board->squares_array[h1] == R))
        {
            MoveList_insert(move_list, encode_move(e1, g1, set_castle_flag(0)));
        }

        if ((board->castlilng_rights & WHITE_QUEENSIDE) && !is_king_in_check(board, WHITE) && !(is_square_attacked(board, d1, WHITE)) && !is_square_attacked(board, c1, WHITE) && (from_square == e1) && (board->squares_array[b1] == NO_PIECE) && (board->squares_array[c1] == NO_PIECE) && (board->squares_array[d1] == NO_PIECE) && (board->squares_array[a1] == R))
        {
            MoveList_insert(move_list, encode_move(e1, c1, set_castle_flag(1)));
        }

        break;
    case BLACK:
        if ((board->castlilng_rights & BLACK_KINGSIDE) && !is_king_in_check(board, BLACK) && !(is_square_attacked(board, f8, BLACK)) && !is_square_attacked(board, g8, BLACK) && (from_square == e8) && (board->squares_array[f8] == NO_PIECE) && (board->squares_array[g8] == NO_PIECE) && (board->squares_array[h8] == r))
        {
            MoveList_insert(move_list, encode_move(e8, g8, set_castle_flag(0)));
        }

        if ((board->castlilng_rights & BLACK_QUEENSIDE) && !is_king_in_check(board, BLACK) && !(is_square_attacked(board, d8, BLACK)) && !is_square_attacked(board, c8, BLACK) && (from_square == e8) && (board->squares_array[b8] == NO_PIECE) && (board->squares_array[c8] == NO_PIECE) && (board->squares_array[d8] == NO_PIECE) && (board->squares_array[a8] == r))
        {
            MoveList_insert(move_list, encode_move(e8, c8, set_castle_flag(1)));
        }

        break;
    default:
        break;
    }
}

void insert_king_moves(Board *board, MoveList *move_list, Square from_square)
{
    insert_king_attacks(board, move_list, from_square);
    insert_king_castles(board, move_list, from_square);
}

void insert_quiet_pawn_moves(Board *board, MoveList *move_list, Square from_square)
{
    Side side = board->side_to_move;

    u64 moves_bitboard = pawn_quiet_moves(from_square, side) & ~board->side_bitboards[BOTH];

    Board temp = {0};

    switch (side)
    {
    case WHITE:

        if (set_bit(EMPTY_BITBOARD, from_square) & FIRST_AND_SECOND_RANK & ~FIRST_RANK)
        {
            if (board->squares_array[from_square + 8] == NO_PIECE)
            {
                Move move = encode_move(from_square, from_square + 8, set_quiet_move_flag());

                memcpy(&temp, board, sizeof(Board));

                int fail = make_move(&temp, move);

                if (!fail)
                {
                    MoveList_insert(move_list, move);
                }
            }

            // Double pawn pushes
            if ((board->squares_array[from_square + 16] == NO_PIECE) && (board->squares_array[from_square + 8] == NO_PIECE))
            {
                Move move = encode_move(from_square, from_square + 16, set_double_pawn_push_flag());

                memcpy(&temp, board, sizeof(Board));

                int fail = make_move(&temp, move);

                if (!fail)
                {
                    MoveList_insert(move_list, move);
                }
            }
        }
        else if (set_bit(EMPTY_BITBOARD, from_square) & SEVENTH_AND_EIGHTH_RANK & ~EIGHTH_RANK)
        {

            while (moves_bitboard)
            {

                Square to_square = get_lsb_index(moves_bitboard);

                Move move = encode_move(from_square, to_square, set_promotion_flag(Q, 0));

                memcpy(&temp, board, sizeof(Board));

                int fail = make_move(&temp, move);

                if (!fail)
                {
                    MoveList_insert(move_list, move);

                    MoveList_insert(move_list, encode_move(from_square, to_square, set_promotion_flag(R, 0)));
                    MoveList_insert(move_list, encode_move(from_square, to_square, set_promotion_flag(N, 0)));
                    MoveList_insert(move_list, encode_move(from_square, to_square, set_promotion_flag(B, 0)));
                }

                moves_bitboard = pop_bit(moves_bitboard, to_square);
            }
        }
        else
        {
            while (moves_bitboard)
            {

                Square to_square = get_lsb_index(moves_bitboard);

                Move move = encode_move(from_square, to_square, set_quiet_move_flag());

                memcpy(&temp, board, sizeof(Board));

                int fail = make_move(&temp, move);

                if (!fail)
                {
                    MoveList_insert(move_list, move);
                }

                moves_bitboard = pop_bit(moves_bitboard, to_square);
            }
        }
        break;
    case BLACK:

        if (set_bit(EMPTY_BITBOARD, from_square) & SEVENTH_AND_EIGHTH_RANK & ~EIGHTH_RANK)
        {
            if (board->squares_array[from_square - 8] == NO_PIECE)
            {
                Move move = encode_move(from_square, from_square - 8, set_quiet_move_flag());

                memcpy(&temp, board, sizeof(Board));

                int fail = make_move(&temp, move);

                if (!fail)
                {
                    MoveList_insert(move_list, move);
                }
            }

            // Double pawn pushes
            if ((board->squares_array[from_square - 16] == NO_PIECE) && (board->squares_array[from_square - 8] == NO_PIECE))
            {
                Move move = encode_move(from_square, from_square - 16, set_double_pawn_push_flag());

                memcpy(&temp, board, sizeof(Board));

                int fail = make_move(&temp, move);

                if (!fail)
                {
                    MoveList_insert(move_list, move);
                }
            }
        }
        else if (set_bit(EMPTY_BITBOARD, from_square) & FIRST_AND_SECOND_RANK & ~FIRST_RANK)
        {

            while (moves_bitboard)
            {
                Square to_square = get_lsb_index(moves_bitboard);

                Move move = encode_move(from_square, to_square, set_promotion_flag(q, 0));

                memcpy(&temp, board, sizeof(Board));

                int fail = make_move(&temp, move);

                if (!fail)
                {
                    MoveList_insert(move_list, move);

                    MoveList_insert(move_list, encode_move(from_square, to_square, set_promotion_flag(r, 0)));
                    MoveList_insert(move_list, encode_move(from_square, to_square, set_promotion_flag(n, 0)));
                    MoveList_insert(move_list, encode_move(from_square, to_square, set_promotion_flag(b, 0)));
                }

                moves_bitboard = pop_bit(moves_bitboard, to_square);
            }
        }
        else
        {

            while (moves_bitboard)
            {
                Square to_square = get_lsb_index(moves_bitboard);

                Move move = encode_move(from_square, to_square, set_quiet_move_flag());

                memcpy(&temp, board, sizeof(Board));

                int fail = make_move(&temp, move);

                if (!fail)
                {
                    MoveList_insert(move_list, move);
                }

                moves_bitboard = pop_bit(moves_bitboard, to_square);
            }
        }
        break;
    default:
        break;
    }
}

void insert_pawn_attacks(Board *board, MoveList *move_list, Square from_square)
{
    Side side = board->side_to_move;

    u64 moves_bitboard = pawn_attacks(from_square, side) & board->side_bitboards[BOTH] & ~board->side_bitboards[side];

    Board temp = {0};

    switch (side)
    {
    case WHITE:

        // Handle Promotions
        if (set_bit(EMPTY_BITBOARD, from_square) & SEVENTH_AND_EIGHTH_RANK & ~EIGHTH_RANK)
        {

            while (moves_bitboard)
            {
                Square to_square = get_lsb_index(moves_bitboard);

                Move move = encode_move(from_square, to_square, set_promotion_flag(Q, 1));

                memcpy(&temp, board, sizeof(Board));

                int fail = make_move(&temp, move);

                if (!fail)
                {
                    MoveList_insert(move_list, move);

                    MoveList_insert(move_list, encode_move(from_square, to_square, set_promotion_flag(R, 1)));
                    MoveList_insert(move_list, encode_move(from_square, to_square, set_promotion_flag(N, 1)));
                    MoveList_insert(move_list, encode_move(from_square, to_square, set_promotion_flag(B, 1)));
                }

                moves_bitboard = pop_bit(moves_bitboard, to_square);
            }
        }
        else
        {

            while (moves_bitboard)
            {
                Square to_square = get_lsb_index(moves_bitboard);

                Move move = encode_move(from_square, to_square, set_capture_flag());

                memcpy(&temp, board, sizeof(Board));

                int fail = make_move(&temp, move);

                if (!fail)
                {
                    MoveList_insert(move_list, move);
                }

                moves_bitboard = pop_bit(moves_bitboard, to_square);
            }
        }
        break;
    case BLACK:

        // Handle Pawn Promotions
        if (set_bit(EMPTY_BITBOARD, from_square) & FIRST_AND_SECOND_RANK & ~FIRST_RANK)
        {

            while (moves_bitboard)
            {
                Square to_square = get_lsb_index(moves_bitboard);

                Move move = encode_move(from_square, to_square, set_promotion_flag(q, 1));

                memcpy(&temp, board, sizeof(Board));

                int fail = make_move(&temp, move);

                if (!fail)
                {
                    MoveList_insert(move_list, move);

                    MoveList_insert(move_list, encode_move(from_square, to_square, set_promotion_flag(r, 1)));
                    MoveList_insert(move_list, encode_move(from_square, to_square, set_promotion_flag(n, 1)));
                    MoveList_insert(move_list, encode_move(from_square, to_square, set_promotion_flag(b, 1)));
                }

                moves_bitboard = pop_bit(moves_bitboard, to_square);
            }
        }
        else
        {

            while (moves_bitboard)
            {
                Square to_square = get_lsb_index(moves_bitboard);

                Move move = encode_move(from_square, to_square, set_capture_flag());

                memcpy(&temp, board, sizeof(Board));

                int fail = make_move(&temp, move);

                if (!fail)
                {
                    MoveList_insert(move_list, move);
                }

                moves_bitboard = pop_bit(moves_bitboard, to_square);
            }
        }
        break;
    default:
        break;
    }
}

void insert_pawn_enpassants(Board *board, MoveList *move_list)
{
    Square ep_square = board->enpassant_square;
    if (ep_square == NO_SQUARE)
    {
        return;
    }

    Side side = board->side_to_move;

    u64 moves_bitboard = pawn_attacks(ep_square, side ? WHITE : BLACK) & board->piece_bitboards[side ? p : P];

    Board temp = {0};

    while (moves_bitboard)
    {
        Square from_square = get_lsb_index(moves_bitboard);

        Move move = encode_move(from_square, ep_square, set_enpassant_flag());

        memcpy(&temp, board, sizeof(Board));

        int fail = make_move(&temp, move);

        if (!fail)
        {
            MoveList_insert(move_list, move);
        }

        moves_bitboard = pop_bit(moves_bitboard, from_square);
    }
}

void insert_pawn_moves(Board *board, MoveList *move_list, Square from_square)
{
    insert_quiet_pawn_moves(board, move_list, from_square);
    insert_pawn_attacks(board, move_list, from_square);
}

void generate_moves(Board *board, MoveList *move_list)
{
    Side side = board->side_to_move;

    u64 side_occupancies = board->side_bitboards[side];

    insert_pawn_enpassants(board, move_list);

    while (side_occupancies)
    {
        Square lsb_square = get_lsb_index(side_occupancies);

        Piece piece = board->squares_array[lsb_square];

        switch (side)
        {
        case WHITE:
            switch (piece)
            {
            case P:
                insert_pawn_moves(board, move_list, lsb_square);
                break;
            case N:
                insert_knight_moves(board, move_list, lsb_square);
                break;
            case B:
                insert_bishop_moves(board, move_list, lsb_square);
                break;
            case R:
                insert_rook_moves(board, move_list, lsb_square);
                break;
            case Q:
                insert_queen_moves(board, move_list, lsb_square);
                break;
            case K:
                insert_king_moves(board, move_list, lsb_square);
                break;

            default:
                break;
            }

            break;

        case BLACK:

            switch (piece)
            {
            case p:
                insert_pawn_moves(board, move_list, lsb_square);
                break;
            case n:
                insert_knight_moves(board, move_list, lsb_square);
                break;
            case b:
                insert_bishop_moves(board, move_list, lsb_square);
                break;
            case r:
                insert_rook_moves(board, move_list, lsb_square);
                break;
            case q:
                insert_queen_moves(board, move_list, lsb_square);
                break;
            case k:
                insert_king_moves(board, move_list, lsb_square);
                break;

            default:
                break;
            }
            break;

        default:
            break;
        }

        side_occupancies = pop_bit(side_occupancies, lsb_square);
    }
}

void print_move(Move move)
{
    char move_str[6] = {'\0'};

    char *to_str = convert_square_to_str(get_to(move));
    char *from_str = convert_square_to_str(get_from(move));

    uint8_t promoted_mask = get_promoted_piece_mask(move);

    move_str[0] = from_str[0];
    move_str[1] = from_str[1];
    move_str[2] = to_str[0];
    move_str[3] = to_str[1];

    switch (promoted_mask)
    {
    case QUEEN_PROMOTION_MASK:
        move_str[4] = 'q';
        break;

    case KNIGHT_PROMOTION_MASK:
        move_str[4] = 'n';

        break;

    case ROOK_PROMOTION_MASK:
        move_str[4] = 'r';

        break;

    case BISHOP_PROMOTION_MASK:
        move_str[4] = 'b';

        break;
    default:
        break;
    }

    printf("%s", move_str);
}

void MoveList_print(MoveList *move_list)
{
    for (unsigned int i = 0; i < move_list->count; i++)
    {
        print_move(move_list->moves[i]);
        printf("\n");
    }
}

u64 perft(Board *board, int depth)
{
    if (depth < 0)
    {
        fprintf(stderr, "perft: what the fuck are you doing depth should be a whole number\n");
        return -1;
    }
    u64 nodes = 0ULL;
    MoveList move_list = {0};

    if (depth == 0)
    {
        return 1ULL;
    }
    else
    {
        generate_moves(board, &move_list);

        for (unsigned int i = 0; i < move_list.count; i++)
        {
            Board temp = {0};
            memcpy(&temp, board, sizeof(Board));
            make_move(board, move_list.moves[i]);
            nodes += perft(board, depth - 1);
            memcpy(board, &temp, sizeof(Board));
        }

        return nodes;
    }
}

void splitperft(Board *board, int depth)
{
    MoveList move_list = {0};
    generate_moves(board, &move_list);

    Board temp = {0};
    memcpy(&temp, board, sizeof(Board));

    for (unsigned int i = 0; i < move_list.count; i++)
    {
        print_move(move_list.moves[i]);
        make_move(board, move_list.moves[i]);
        printf(" - %lld\n", perft(board, depth - 1));
        memcpy(board, &temp, sizeof(Board));
    }
}