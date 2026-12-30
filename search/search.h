#ifndef SEARCH_H

#define SEARCH_H

#include "../move/move.h"
#include "../board/board.h"
#include "../eval/eval.h"

#include <string.h>


typedef struct
{
    Move move;
    int eval;
} SearchResult;

SearchResult negamax(Board *board, int depth);

#endif