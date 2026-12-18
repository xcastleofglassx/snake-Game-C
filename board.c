#include <stdio.h>
#include "board.h"

void initboard(char board[ROWS][COLS])
{
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            if (i == 0 || j == 0 || i == ROWS - 1 || j == COLS - 1)
            {
                board[i][j] = '#';
            }
            else
            {
                board[i][j] = ' ';
            }
        }
    }
}

void printboard(char board[ROWS][COLS])
{
    printf("\033[H\033[2J");
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}
