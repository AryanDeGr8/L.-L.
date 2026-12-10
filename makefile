NAME := ll


CFILES := main.c bitboard/bitboard.c uci/uci.c sliders/sliders.c nonsliders/nonsliders.c fen/fen.c 
CFLAGS := -Ofast

all:
	gcc $(CFLAGS) $(CFILES) -o $(NAME)

clean:
	rm -f ll %.o

