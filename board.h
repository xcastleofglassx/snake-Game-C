#ifndef BOARD_H
#define BOARD_H

#define ROWS 15
#define COLS 30
#define MAX_LENGTH ((ROWS - 2) * (COLS - 2))

void initboard(char board[ROWS][COLS]);
void printboard(char board[ROWS][COLS]);

#endif
