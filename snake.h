#ifndef SNAKE_H
#define SNAKE_H

#include "board.h"

typedef struct
{
    int bodyX[MAX_LENGTH];
    int bodyY[MAX_LENGTH];
    int length;
    char direction;
} Snake;

void initSnake(Snake *snake);
void changeDirection(Snake *snake, int ch);
int moveSnake(Snake *snake, int foodX, int foodY);
int occupiesCell(const Snake *snake, int x, int y);

#endif
