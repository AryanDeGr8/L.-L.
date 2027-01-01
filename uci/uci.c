#include "uci.h"

#define MAX_COMMAND_LEN 32768

void display_uci_command_output()
{
    printf("id name L. L.\n");
    // id author AryanDéGr8
    printf("id author AryanDéGr8\n");

    printf("uciok\n");
}

void display_isready_command_output()
{
    printf("readyok\n");
}

void tokenize_str(Tokenizer *tokenizer, char *str)
{
    const char delim[] = " \t\r\n";

    char *token = strtok(str, delim);

    int count = 0;

    while (token != NULL && tokenizer->count < MAX_TOKENS)
    {

        tokenizer->tokens[count] = token;
        tokenizer->count++;

        token = strtok(NULL, delim);

        count++;
    }
}

void print_tokens(Tokenizer *tokenizer)
{
    for (int i = 0; i < tokenizer->count; i++)
    {
        printf("%s %d\n", tokenizer->tokens[i], i);
    }
}

void print_legal_moves(Board *board)
{
    MoveList move_list = {0};

    generate_moves(board, &move_list);

    MoveList_print(&move_list);
}

void parse_position_command(Tokenizer *tokenizer, Board *board)
{

    memset(board, 0, sizeof(Board));

    char board_pieces_str[80];
    char side_to_move_str[2];
    char castling_rights_str[5];
    char ep_square_str[3];
    char halfmove_clock_str[5];
    char fullmove_counter_str[5];

    if (tokenizer->tokens[1] != NULL && (strcmp(tokenizer->tokens[1], "startpos") == 0))
    {
        char fen[] = PERFT_POSITION_1;
        read_fen(board, fen);

        if (tokenizer->tokens[2] != NULL && (strcmp(tokenizer->tokens[2], "moves") == 0))
        {

            MoveList move_list = {0};

            for (int i = 3; (tokenizer->tokens[i] != NULL); i++)
            {

                int len_move = strlen(tokenizer->tokens[i]);

                if ((len_move != 4) && (len_move != 5))
                {
                    // printf("THIS WAS HIT: LENGTH OF MOVE IS %d\n", len_move);
                    break;
                }

                Square from_square = (7 - tokenizer->tokens[i][0] + 'a') + 8 * (tokenizer->tokens[i][1] - '1');
                Square to_square = (7 - tokenizer->tokens[i][2] + 'a') + 8 * (tokenizer->tokens[i][3] - '1');

                // printf("%d %d\n", from_square, to_square);

                uint8_t promoted_piece_mask = 0U;

                if (len_move == 5)
                {
                    switch (tokenizer->tokens[i][4])
                    {
                    case 'q':
                        promoted_piece_mask = QUEEN_PROMOTION_MASK;
                        break;

                    case 'r':
                        promoted_piece_mask = ROOK_PROMOTION_MASK;
                        break;
                    case 'n':
                        promoted_piece_mask = KNIGHT_PROMOTION_MASK;
                        break;
                    case 'b':
                        promoted_piece_mask = BISHOP_PROMOTION_MASK;
                        break;
                    default:
                        break;
                    }
                }

                memset(&move_list, 0, sizeof(MoveList));
                generate_moves(board, &move_list);

                for (unsigned int move_count = 0; move_count < move_list.count; move_count++)
                {
                    Move move = move_list.moves[move_count];
                    if ((get_to(move) == to_square) && (get_from(move) == from_square) && (get_promoted_piece_mask(move) == promoted_piece_mask))
                    {
                        make_move(board, move);
                        break;
                    }
                }
            }
        }
    }
    else

    {
        if ((tokenizer->tokens[1] == NULL) ||
            (tokenizer->tokens[2] == NULL) ||
            (tokenizer->tokens[3] == NULL) ||
            (tokenizer->tokens[4] == NULL) ||
            (tokenizer->tokens[5] == NULL) ||
            (tokenizer->tokens[6] == NULL) ||
            (tokenizer->tokens[7] == NULL) ||
            (strcmp(tokenizer->tokens[1], "fen") != 0))
        {
            fprintf(stderr, "USAGE: position [ fen <fenstring> | startpos ] moves <move1> ... <movei>\n");
            return;
        }
        strncpy(board_pieces_str, tokenizer->tokens[2], sizeof(board_pieces_str));
        strncpy(side_to_move_str, tokenizer->tokens[3], sizeof(side_to_move_str));
        strncpy(castling_rights_str, tokenizer->tokens[4], sizeof(castling_rights_str));
        strncpy(ep_square_str, tokenizer->tokens[5], sizeof(ep_square_str));
        strncpy(halfmove_clock_str, tokenizer->tokens[6], sizeof(halfmove_clock_str));
        strncpy(fullmove_counter_str, tokenizer->tokens[7], sizeof(fullmove_counter_str));

        set_up_position(board,
                        board_pieces_str,
                        side_to_move_str,
                        castling_rights_str,
                        ep_square_str,
                        halfmove_clock_str,
                        fullmove_counter_str);

        if (tokenizer->tokens[8] != NULL && (strcmp(tokenizer->tokens[8], "moves") == 0))
        {

            MoveList move_list = {0};

            for (int i = 9; (tokenizer->tokens[i] != NULL); i++)
            {

                int len_move = strlen(tokenizer->tokens[i]);

                if ((len_move != 4) && (len_move != 5))
                {
                    // printf("THIS WAS HIT: LENGTH OF MOVE IS %d\n", len_move);
                    break;
                }

                Square from_square = (7 - tokenizer->tokens[i][0] + 'a') + 8 * (tokenizer->tokens[i][1] - '1');
                Square to_square = (7 - tokenizer->tokens[i][2] + 'a') + 8 * (tokenizer->tokens[i][3] - '1');

                printf("%d %d\n", from_square, to_square);

                uint8_t promoted_piece_mask = 0U;

                if (len_move == 5)
                {
                    switch (tokenizer->tokens[i][4])
                    {
                    case 'q':
                        promoted_piece_mask = QUEEN_PROMOTION_MASK;
                        break;

                    case 'r':
                        promoted_piece_mask = ROOK_PROMOTION_MASK;
                        break;
                    case 'n':
                        promoted_piece_mask = KNIGHT_PROMOTION_MASK;
                        break;
                    case 'b':
                        promoted_piece_mask = BISHOP_PROMOTION_MASK;
                        break;
                    default:
                        break;
                    }
                }

                memset(&move_list, 0, sizeof(MoveList));
                generate_moves(board, &move_list);

                for (unsigned int move_count = 0; move_count < move_list.count; move_count++)
                {
                    Move move = move_list.moves[move_count];
                    if ((get_to(move) == to_square) && (get_from(move) == from_square) && (get_promoted_piece_mask(move) == promoted_piece_mask))
                    {
                        make_move(board, move);
                        break;
                    }
                }
            }
        }
    }
}

void parse_go_command(Board *board)
{
    time_t wtime = 0;
    time_t btime = 0;
    time_t winc = 0;
    time_t binc = 0;

    u64 nodes = 0;
    int depth = 0;

    srand(time(NULL));
    MoveList move_list = {0};

    generate_moves(board, &move_list);

    SearchResult result = negamax(board, 6);

    // Move move = move_list.moves[rand() % move_list.count];

    printf("bestmove ");
    print_move(result.move);
    printf("\n");
}

void print_position(Board *board)
{
    print_board(board);
}

void initialise_uci()
{
    Board current_board = {0};

    char command[MAX_COMMAND_LEN];

    Tokenizer tokenizer = {0};

    while (fgets(command, sizeof(command), stdin) != NULL)
    {

        memset(&tokenizer, 0, sizeof(Tokenizer));

        tokenize_str(&tokenizer, command);

        // print_tokens(&tokenizer);

        if (tokenizer.tokens[0] != NULL && (strcmp(tokenizer.tokens[0], "uci") == 0))
        {
            display_uci_command_output();
        }
        else if (tokenizer.tokens[0] != NULL && (strcmp(tokenizer.tokens[0], "quit") == 0))
        {
            break;
        }
        else if (tokenizer.tokens[0] != NULL && (strcmp(tokenizer.tokens[0], "position") == 0))
        {
            parse_position_command(&tokenizer, &current_board);
        }
        else if (tokenizer.tokens[0] != NULL && (strcmp(tokenizer.tokens[0], "isready") == 0))
        {
            display_isready_command_output();
        }
        else if (tokenizer.tokens[0] != NULL && (strcmp(tokenizer.tokens[0], "printpos") == 0))
        {
            print_board(&current_board);

            printf("Current evaluation: %d\n\n", evaluate(&current_board));
        }
        else if (tokenizer.tokens[0] != NULL && (strcmp(tokenizer.tokens[0], "runperftsuite") == 0))
        {
            run_perft_suite();
        }
        else if (tokenizer.tokens[0] != NULL && (strcmp(tokenizer.tokens[0], "go") == 0))
        {
            parse_go_command(&current_board);
        }
        else if (tokenizer.tokens[0] != NULL && (strcmp(tokenizer.tokens[0], "ucinewgame") == 0))
        {
        }
        else if (tokenizer.tokens[0] != NULL && (strcmp(tokenizer.tokens[0], "setoption") == 0))
        {
        }
        else if (tokenizer.tokens[0] != NULL && (strcmp(tokenizer.tokens[0], "printmoves") == 0))
        {
            print_legal_moves(&current_board);
        }
        else
        {
            // fprintf(stderr, "Invalid Command!\n");
        }

        // essential
        fflush(stdout);
        fflush(stderr);
    }

    return;
}