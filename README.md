# Snake Game in C

A terminal-based Snake game written in C as a personal programming project. The game uses a 15 × 30 board, keyboard controls, random food placement, scoring, and wall and body collision detection.

## Build and run

Requirements: Linux or another compatible POSIX terminal, GCC and Make.

```sh
make
./snake
```

Use W, A, S and D (lowercase) to move, and Q (either case) to quit. Eat food (`*`) to grow and earn points. Fill the board to win. Avoid walls and your own body.

## Project structure

- `main.c`: program entry point
- `game.c` / `game.h`: game loop, food generation and score
- `snake.c` / `snake.h`: snake movement, growth and collision detection
- `board.c` / `board.h`: board initialization and rendering
- `input.c` / `input.h`: non-blocking keyboard input and terminal restoration
- `Makefile`: build and clean targets

The project practices arrays, structures, pointers, functions, modular programming and POSIX terminal input. It does not require external game libraries. Native Windows terminals are not supported.

To remove build artifacts, run `make clean`.
