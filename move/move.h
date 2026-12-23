#ifndef MOVE_H

#define MOVE_H

#include "../bitboard/bitboard.h"

#include "../board/board.h"

#include "../sliders/sliders.h"

#include "../nonsliders/nonsliders.h"

typedef unsigned short int Move;

#define MAX_MOVES 256

#define QUIET_MOVE_MASK 0U
#define DOUBLE_PAWN_PUSH_MASK 1U
#define KING_CASTLE_MASK 2U
#define QUEEN_CASTLE_MASK 3U
#define CAPTURE_MASK 4U
#define EN_PASSANT_MASK 5U
#define KNIGHT_PROMOTION_MASK 8U
#define BISHOP_PROMOTION_MASK 9U
#define ROOK_PROMOTION_MASK 10U
#define QUEEN_PROMOTION_MASK 11U

typedef struct
{
    Move moves[MAX_MOVES];
    unsigned int count;
} MoveList;

typedef unsigned char uint8_t;

// flags  to     from
// 0000   000000 000000

Square get_to(Move move);

Square get_from(Move move);

uint8_t get_flags(Move);

uint8_t get_promoted_piece_mask(Move move);

uint8_t is_castle(Move move);

uint8_t is_capture(Move move);

uint8_t is_enpassant(Move move);

uint8_t is_quiet_move(Move move);

uint8_t is_double_pawn_push(Move move);

Move encode_move(Square to, Square from, uint8_t flags);

uint8_t set_promotion_flag(Piece piece, uint8_t is_capture);

uint8_t set_castle_flag(uint8_t is_queenside);

uint8_t set_double_pawn_push_flag();

uint8_t set_quiet_move_flag();

uint8_t set_enpassant_flag();

uint8_t set_capture_flag();

int is_king_in_check(const Board *board, Side side);

int make_move(Board *board, Move move);

void MoveList_insert(MoveList *move_list, Move move);

void generate_moves(Board *board, MoveList *move_list);

void print_move(Move move);

void MoveList_print(MoveList *move_list);

u64 perft(Board *board, int depth);

void splitperft(Board *board, int depth);

#endif