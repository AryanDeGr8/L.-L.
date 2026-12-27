#include "fen.h"

int ascii_to_pieces[] = {
    ['P'] = P,
    ['N'] = N,
    ['B'] = B,
    ['R'] = R,
    ['Q'] = Q,
    ['K'] = K,
    ['p'] = p,
    ['n'] = n,
    ['b'] = b,
    ['r'] = r,
    ['q'] = q,
    ['k'] = k,
};

void set_board_pieces(Board *board, char *piece_str)
{
    Square square = a8;

    while (*piece_str)
    {
        if (*piece_str == '/')
        {
            piece_str++;
            continue;
        }

        if (*piece_str <= '8' && *piece_str >= '1')
        {
            for (int i = 0; i < ((*piece_str) - ('8' - 8)); i++)
            {
                board->squares_array[square] = NO_PIECE;
                square--;
            }
            piece_str++;
        }
        else
        {

            u64 bitmask = set_bit(EMPTY_BITBOARD, square);

            board->squares_array[square] = ascii_to_pieces[(int)*piece_str];

            Piece piece = ascii_to_pieces[(int)*piece_str];
            Side side = (piece >= P && piece <= K) ? WHITE : BLACK;

            board->piece_bitboards[piece] |= bitmask;

            board->side_bitboards[side] |= bitmask;

            square--;
            piece_str++;
        }
    }

    board->side_bitboards[BOTH] |= board->side_bitboards[WHITE] | board->side_bitboards[BLACK];
}

void set_board_enpassant_square(Board *board, char *enpassant_str)
{
    if (enpassant_str[0] == '-')
    {
        board->enpassant_square = NO_SQUARE;
    }
    else
    {
        board->enpassant_square = (7 - *enpassant_str + 'a') + 8 * (*(enpassant_str + 1) - '1');
    }
}

void set_board_castling_rights(Board *board, char *castling_str)
{

    while (*castling_str)
    {
        switch (*castling_str)
        {
        case 'K':
            board->castlilng_rights |= WHITE_KINGSIDE;
            break;
        case 'Q':
            board->castlilng_rights |= WHITE_QUEENSIDE;

            break;
        case 'k':
            board->castlilng_rights |= BLACK_KINGSIDE;

            break;
        case 'q':
            board->castlilng_rights |= BLACK_QUEENSIDE;

            break;
        }

        castling_str++;
    }
}

void set_board_side(Board *board, char *side_str)
{
    board->side_to_move = (side_str[0] == 'w') ? WHITE : BLACK;
}

void set_board_halfmove_clock(Board *board, char *halfmove_clock_str)
{
    int halfmove_clock = 0;
    while (*halfmove_clock_str)
    {
        halfmove_clock = halfmove_clock * 10 + (*halfmove_clock_str - '0');
        halfmove_clock_str++;
    }
    board->halfmove_clock = halfmove_clock;
}

void set_board_fullmove_counter(Board *board, char *fullmove_counter_str)
{
    int fullmove_counter = 0;
    while (*fullmove_counter_str)
    {
        fullmove_counter = fullmove_counter * 10 + (*fullmove_counter_str - '0');
        fullmove_counter_str++;
    }
    board->fullmove_counter = fullmove_counter;
}

void read_fen(Board *board, char fen[])
{
    memset(board, 0, sizeof(Board));

    Tokenizer tokenizer = {0};

    tokenize_str(&tokenizer, fen);

    char board_pieces_str[80];
    char side_to_move_str[2];
    char castling_rights_str[5];
    char ep_square_str[3];
    char halfmove_clock_str[5];
    char fullmove_counter_str[5];

    strncpy(board_pieces_str, tokenizer.tokens[0], sizeof(board_pieces_str));
    strncpy(side_to_move_str, tokenizer.tokens[1], sizeof(side_to_move_str));
    strncpy(castling_rights_str, tokenizer.tokens[2], sizeof(castling_rights_str));
    strncpy(ep_square_str, tokenizer.tokens[3], sizeof(ep_square_str));
    strncpy(halfmove_clock_str, tokenizer.tokens[4], sizeof(halfmove_clock_str));
    strncpy(fullmove_counter_str, tokenizer.tokens[5], sizeof(fullmove_counter_str));

    set_up_position(board,
                    board_pieces_str,
                    side_to_move_str,
                    castling_rights_str,
                    ep_square_str,
                    halfmove_clock_str,
                    fullmove_counter_str);

    // const char delim[] = " ";

    // char *token = strtok(fen, delim);

    // int count = 0;

    // while (token != NULL)
    // {
    //     switch (count)
    //     {
    //     case 0:
    //         set_board_pieces(board, token);
    //         break;
    //     case 1:
    //         set_board_side(board, token);
    //         break;
    //     case 2:
    //         set_board_castling_rights(board, token);
    //         break;
    //     case 3:
    //         set_board_enpassant_square(board, token);
    //         break;
    //     case 4:
    //         set_board_halfmove_clock(board, token);
    //         break;
    //     case 5:
    //         set_board_fullmove_counter(board, token);
    //         break;
    //     }

    //     token = strtok(NULL, delim);

    //     count++;
    // }
}

void set_up_position(Board *board,
                     char *board_pieces_str,
                     char *side_to_move_str,
                     char *castling_rights_str,
                     char *ep_square_str,
                     char *halfmove_clock_str,
                     char *fullmove_counter_str)
{
    set_board_pieces(board, board_pieces_str);
    set_board_side(board, side_to_move_str);
    set_board_castling_rights(board, castling_rights_str);
    set_board_enpassant_square(board, ep_square_str);
    set_board_halfmove_clock(board, halfmove_clock_str);
    set_board_fullmove_counter(board, fullmove_counter_str);
}