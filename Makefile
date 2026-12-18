CC = gcc
CPPFLAGS = -D_POSIX_C_SOURCE=200809L
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2
OBJ = main.o game.o snake.o board.o input.o

snake: $(OBJ)
	$(CC) $(LDFLAGS) -o $@ $(OBJ) $(LDLIBS)

main.o: main.c game.h snake.h board.h
game.o: game.c game.h snake.h board.h input.h
snake.o: snake.c snake.h board.h
board.o: board.c board.h
input.o: input.c input.h

.PHONY: clean
clean:
	rm -f $(OBJ) snake
