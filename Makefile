CC=gcc
SRC=./src/notium.c ./src/utils.c
OUTPUT=./build/notium
CFLAGS=-g -O0 -Wall -Wextra -fsanitize=address -lncurses -fno-omit-frame-pointer -fsanitize=undefined

all:
	$(CC) $(CFLAGS) -o $(OUTPUT) $(SRC)

run:
	$(OUTPUT)

clear:
	rm -r $(OUTPUT)
