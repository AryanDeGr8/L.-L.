#ifndef SEARCH_H

#define SEARCH_H

#include "../board/board.h"
#include "../move/move.h"
#include "../eval/eval.h"

#include <string.h>

typedef struct
{
    Move move;
    int eval;
} SearchResult;

SearchResult negamax(Board *board, int depth);

#endif