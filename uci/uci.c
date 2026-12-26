#include "uci.h"

#define MAX_COMMAND_LEN 32768
#define MAX_TOKENS 8192

typedef struct
{
    char *tokens[MAX_TOKENS];
    int count;
} Tokenizer;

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

void tokenize_command(Tokenizer *tokenizer, char *command)
{
    const char delim[] = " \t\r\n";

    char *token = strtok(command, delim);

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
    
}

void initialise_uci()
{
    Board current_board = {0};

    char command[MAX_COMMAND_LEN];

    Tokenizer tokenizer = {0};

    while (fgets(command, sizeof(command), stdin) != NULL)
    {

        memset(&tokenizer, 0, sizeof(Tokenizer));

        tokenize_command(&tokenizer, command);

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
            // parse_position_command(&tokenizer, &current_board);
        }
        else if (tokenizer.tokens[0] != NULL && (strncmp(tokenizer.tokens[0], "isready", 7) == 0))
        {
            display_isready_command_output();
        }
        else
        {
        }

        // if (strncmp(command, "position", 8) == 0)
        // {

        //     // char board_pieces_str[80];
        //     // char side_to_move_str[2];
        //     // char castling_rights_str[5];
        //     // char ep_square_str[3];
        //     // char halfmove_clock_str[5];
        //     // char fullmove_counter_str[5];

        //     // const char delim[] = " ";

        //     // char *token = strtok(command, delim);

        //     // int count = 0;

        //     // while (token != NULL)
        //     // {
        //     //     switch (count)
        //     //     {
        //     //     case 0:
        //     //         set_board_pieces(board, token);
        //     //         break;
        //     //     case 1:
        //     //         set_board_side(board, token);
        //     //         break;
        //     //     case 2:
        //     //         set_board_castling_rights(board, token);
        //     //         break;
        //     //     case 3:
        //     //         set_board_enpassant_square(board, token);
        //     //         break;
        //     //     case 4:
        //     //         set_board_halfmove_clock(board, token);
        //     //         break;
        //     //     case 5:
        //     //         set_board_fullmove_counter(board, token);
        //     //         break;
        //     //     }

        //     //     token = strtok(NULL, delim);

        //     //     count++;
        //     // }
        // }
    }

    return;
}