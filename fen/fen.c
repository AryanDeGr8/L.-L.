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

void read_fen(Board *board, char *fen)
{
    // reset any board state
    memset(board, 0, sizeof(Board));

    char *head = fen;

    // FENs start with the top leftmost square which is a8
    Square square = a8;

    while ((*head != ' '))
    {
        if (*head == '/')
        {
            head++;
            continue;
        }

        if (*head <= '8' && *head >= '1')
        {
            for (int i = 0; i < ((*head) - ('8' - 8)); i++)
            {
                board->squares_array[square] = NO_PIECE;
                square--;
            }
            // square -= ((*head) - ('8' - 8));
            head++;
        }
        else
        {

            u64 bitmask = set_bit(EMPTY_BITBOARD, square);

            board->squares_array[square] = ascii_to_pieces[(int)*head];

            board->piece_bitboards[ascii_to_pieces[(int)*head]] |= bitmask;
            board->side_bitboards[ascii_to_pieces[(int)*head]] |= bitmask;

            square--;
            head++;
        }
    }

    printf("\n\n%c\n\n", *head);
    // while ((*head == ' '))
    // {
    //     head++;
    // }

    head++;

    printf("\n\n%c\n\n", *head);

    switch (*head)
    {
    case 'w':
        board->side_to_move = WHITE;

        break;

    case 'b':
        board->side_to_move = BLACK;

        break;
    }

    // board->side_to_move = (*head == 'b') ? BLACK : WHITE;

    // if (*head == 'w')
    // {
    //     board->side_to_move = WHITE;
    // }
    // else if (*head == 'b')
    // {
    //     board->side_to_move = BLACK;
    // }

    printf("\n\n%c\n\n", *head);

    // while ((*head == ' '))
    // {
    //     head++;
    // }
    head += 2;

    printf("\n\n%c\n\n", *head);

    while ((*head != ' '))
    {
        switch (*head)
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

        head++;
    }

    printf("\n\n%c\n\n", *head);

    // while ((*head == ' '))
    // {
    //     head++;
    // }
    head++;

    printf("\n\n%c\n\n", *head);

    while ((*head != ' '))
    {
        if (*head == '-')
        {
            board->enpassant_square = NO_SQUARE;
            head++;
        }
        else
        {
            board->enpassant_square = (7 - *head + 'a') + 8 * (*(head + 1) - '1');
            head += 2;
        }
    }

    printf("\n\n%c\n\n", *head);

    // while ((*head == ' '))
    // {
    //     head++;
    // }
    head++;

    printf("\n\n%c\n\n", *head);

    int halfmove_clock = 0;
    while ((*head != ' '))
    {
        halfmove_clock = halfmove_clock * 10 + (*head - '0');
        head++;
    }
    board->halfmove_clock = halfmove_clock;

    printf("\n\n%c\n\n", *head);

    // while ((*head == ' '))
    // {
    //     head++;
    // }
    head++;

    printf("\n\n%c\n\n", *head);

    int fullmove_counter = 0;
    while ((*head != ' '))
    {
        fullmove_counter = fullmove_counter * 10 + (*head - '0');
        head++;
    }
    board->fullmove_counter = fullmove_counter;

    printf("\n\n%c\n\n", *head);
}

void read_fen_strtok(Board *board, char *fen)
{

    const char delim[] = " ";

    char *token = strtok(fen, delim);

    while (token != NULL)
    {
        printf("%s\n", token);

        token = strtok(NULL, delim);
    }
}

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