#ifndef UCI_H
#define UCI_H

#include <stdio.h>
#include <string.h>
#include "../fen/fen.h"
#include "../move/move.h"
#include "../perft/perft.h"
#include "../eval/eval.h"
#include "../search/search.h"

#include <stdlib.h>
#include <time.h>

#define MAX_TOKENS 8192

typedef struct
{
    char *tokens[MAX_TOKENS];
    int count;
} Tokenizer;

void tokenize_str(Tokenizer *tokenizer, char *str);

void initialise_uci();

#endif