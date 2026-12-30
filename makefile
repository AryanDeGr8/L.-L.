NAME := ll


CFILES := main.c bitboard/bitboard.c uci/uci.c sliders/sliders.c nonsliders/nonsliders.c fen/fen.c board/board.c move/move.c perft/perft.c eval/eval.c zobrist/zobrist.c search/search.c
CDEBUGFLAGS := -O0 -Wall -Wextra -Wpedantic -fsanitize=address,undefined
CFLAGS := -Ofast


all:
	gcc $(CFLAGS) $(CFILES) -o $(NAME)

debug:
	gcc $(CDEBUGFLAGS) $(CFILES) -o $(NAME)


clean:
	rm -f $(NAME) $(NAME).exe %.o

