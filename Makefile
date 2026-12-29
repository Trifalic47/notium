CC=gcc
SRC=./src/notium.c ./src/utils.c ./src/win_draw.c ./src/input.c ./src/modes.c ./src/buff.c ./src/files.c
OUTPUT=./build/notium
CFLAGS=-g -O0 -Wall -Wextra -fsanitize=address -lncurses -fno-omit-frame-pointer -fsanitize=undefined -Iinclude -DUSE_NCURSES

all:
	$(CC) $(CFLAGS) -o $(OUTPUT) $(SRC)

run:
	$(OUTPUT)

clear:
	rm -r $(OUTPUT)
