#include "search.h"

SearchResult negamax(Board *board, int depth)
{
    SearchResult best_search_result = {0};

    if (depth < 0)
    {
        fprintf(stderr, "negamax: parameter depth cannot be negative!\n");

        return best_search_result;
    }

    Side side = board->side_to_move;

    if (depth == 0)
    {
        best_search_result.eval = evaluate(board);
        return best_search_result;
    }

    MoveList move_list = {0};
    generate_moves(board, &move_list);

    Board temp = {0};
    memcpy(&temp, board, sizeof(Board));

    for (unsigned int i = 0; i < move_list.count; i++)
    {
        make_move(board, move_list.moves[i]);
        if (i != 0)
        {
            SearchResult current_search_result = negamax(board, depth - 1);

            if ((side ? -current_search_result.eval : current_search_result.eval) > best_search_result.eval)
            {
                best_search_result.eval = current_search_result.eval;
                best_search_result.move = move_list.moves[i];
            }
        }
        else
        {
            best_search_result = negamax(board, depth - 1);
            best_search_result.move = move_list.moves[i];
        }

        memcpy(board, &temp, sizeof(Board));
    }

    return best_search_result;
}