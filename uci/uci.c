#include "uci.h"

#define MAX_COMMAND_LEN 32768

void display_uci_command_output()
{
    printf("id name L. L. \n");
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

void parse_position_command(Tokenizer *tokenizer, Board *board)
{

    memset(board, 0, sizeof(Board));

    char board_pieces_str[80];
    char side_to_move_str[2];
    char castling_rights_str[5];
    char ep_square_str[3];
    char halfmove_clock_str[5];
    char fullmove_counter_str[5];

    if (tokenizer->tokens[1] != NULL && (strncmp(tokenizer->tokens[1], "startpos", 8) == 0))
    {
        char fen[] = PERFT_POSITION_1;
        read_fen(board, fen);
    }
    else

    {
        if ((tokenizer->tokens[1] == NULL) || (tokenizer->tokens[2] == NULL) || (tokenizer->tokens[3] == NULL) || (tokenizer->tokens[4] == NULL) || (tokenizer->tokens[5] == NULL) || (tokenizer->tokens[6] == NULL))
        {
            fprintf(stderr, "usage: position fen moves\n");
            return;
        }
        strncpy(board_pieces_str, tokenizer->tokens[1], sizeof(board_pieces_str));
        strncpy(side_to_move_str, tokenizer->tokens[2], sizeof(side_to_move_str));
        strncpy(castling_rights_str, tokenizer->tokens[3], sizeof(castling_rights_str));
        strncpy(ep_square_str, tokenizer->tokens[4], sizeof(ep_square_str));
        strncpy(halfmove_clock_str, tokenizer->tokens[5], sizeof(halfmove_clock_str));
        strncpy(fullmove_counter_str, tokenizer->tokens[6], sizeof(fullmove_counter_str));

        set_up_position(board,
                        board_pieces_str,
                        side_to_move_str,
                        castling_rights_str,
                        ep_square_str,
                        halfmove_clock_str,
                        fullmove_counter_str);
    }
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

        print_tokens(&tokenizer);

        if (tokenizer.tokens[0] != NULL && (strncmp(tokenizer.tokens[0], "uci", 3) == 0))
        {
            display_uci_command_output();
        }
        else if (tokenizer.tokens[0] != NULL && (strncmp(tokenizer.tokens[0], "quit", 4) == 0))
        {
            break;
        }
        else if (tokenizer.tokens[0] != NULL && (strncmp(tokenizer.tokens[0], "position", 8) == 0))
        {
            parse_position_command(&tokenizer, &current_board);
        }
        else if (tokenizer.tokens[0] != NULL && (strncmp(tokenizer.tokens[0], "isready", 7) == 0))
        {
            display_isready_command_output();
        }
        else if (tokenizer.tokens[0] != NULL && (strncmp(tokenizer.tokens[0], "printpos", 8) == 0))
        {
            print_board(&current_board);
        }
        else if (tokenizer.tokens[0] != NULL && (strncmp(tokenizer.tokens[0], "runperftsuite", 13) == 0))
        {
            run_perft_suite();
        }
        else
        {
            fprintf(stderr, "Invalid Command!\n");
        }
    }

    return;
}