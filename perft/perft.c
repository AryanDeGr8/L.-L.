#include "perft.h"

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

char *perft_position_by_number(int index)
{
    switch (index)
    {
    case 0:
        return PERFT_POSITION_1;
        break;
    case 1:
        return PERFT_POSITION_2;

        break;
    case 2:
        return PERFT_POSITION_3;

        break;
    case 3:
        return PERFT_POSITION_4;

        break;
    case 4:
        return PERFT_POSITION_5;

        break;
    case 5:
        return PERFT_POSITION_6;

        break;
    default:

        return "";
        break;
    }
}

void run_perft_suite()
{

    u64 expected_results[6][10] = {
        // Start Position
        {
            20ULL,
            400ULL,
            8902ULL,
            197281ULL,
            4865609ULL,
            119060324ULL,
            3195901860ULL,
        },
        // Kiwipete
        {
            48ULL,
            2039ULL,
            97862ULL,
            4085603ULL,
            193690690ULL,
            8031647685ULL,
        },

        // Position 3
        {
            14ULL,
            191ULL,
            2812ULL,
            43238ULL,
            674624ULL,
            11030083ULL,
            178633661ULL,
            3009794393ULL,
        },

        // Position 4
        {
            6ULL,
            264ULL,
            9467ULL,
            422333ULL,
            15833292ULL,
            706045033ULL,
        },

        // Position 5
        {
            44ULL,
            1486ULL,
            62379ULL,
            2103487ULL,
            89941194ULL,
        },

        // Position 6
        {
            46ULL,
            2079ULL,
            89890ULL,
            3894594ULL,
            164075551ULL,
            6923051137ULL,
        },
    };

    int depths[6] = {7, 6, 8, 6, 5, 6};

    Board board = {0};

    printf("\n\nRunning the L. L. perft test suite...\n\n");

    for (int i = 0; i < 6; i++)
    {
        char fen[500] = {'\0'};
        strncpy(fen, perft_position_by_number(i), sizeof(fen));

        read_fen(&board, fen);

        printf("Running perft for position %d: \n\n", i + 1);

        for (int j = 1; j <= depths[i]; j++)
        {
            u64 expected = expected_results[i][j - 1];

            u64 actual = perft(&board, j);

            printf("%s: expected: %lld actual: %lld\n", (expected == actual) ? "PASS" : "FAIL", expected, actual);
        }
        printf("\n");
    }
}