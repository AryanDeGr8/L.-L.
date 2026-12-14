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

    while (*head && (*head != ' '))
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

            board->squares_array[square] = ascii_to_pieces[*head];

            board->piece_bitboards[ascii_to_pieces[*head]] |= bitmask;
            board->side_bitboards[ascii_to_pieces[*head]] |= bitmask;

            square--;
            head++;
        }
    }

    // while (*head && (*head == ' '))
    // {
    //     head++;
    // }

    head++;

    // switch (*head)
    // {
    // case 'w':
    //     board->side_to_move = WHITE;

    //     break;

    // case 'b':
    //     board->side_to_move = BLACK;

    //     break;
    // }

    board->side_to_move = (*head == 'w') ? WHITE : BLACK;

    // if ((*head) == 'w')
    // {
    //     board->side_to_move = WHITE;
    // }
    // else if ((*head) == 'b')
    // {
    //     board->side_to_move = BLACK;
    // }

    // while (*head && (*head == ' '))
    // {
    //     head++;
    // }
    head += 2;

    while (*head && (*head != ' '))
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

    // while (*head && (*head == ' '))
    // {
    //     head++;
    // }
    head++;

    while (*head && (*head != ' '))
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

    // while (*head && (*head == ' '))
    // {
    //     head++;
    // }
    head++;

    int halfmove_clock = 0;
    while (*head && (*head != ' '))
    {
        halfmove_clock = halfmove_clock * 10 + (*head - '0');
        head++;
    }
    board->halfmove_clock = halfmove_clock;

    // while (*head && (*head == ' '))
    // {
    //     head++;
    // }
    head++;

    int fullmove_counter = 0;
    while (*head && (*head != ' '))
    {
        fullmove_counter = fullmove_counter * 10 + (*head - '0');
        head++;
    }
    board->fullmove_counter = fullmove_counter;
}