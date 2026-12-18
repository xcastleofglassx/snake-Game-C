#include "snake.h"

void initSnake(Snake *snake)
{
    snake->bodyX[0] = COLS / 2;
    snake->bodyY[0] = ROWS / 2;
    snake->length = 1;
    snake->direction = 'L';
}

void changeDirection(Snake *snake, int ch)
{
    if (ch == 'w' && (snake->direction != 'D' || snake->length == 1))
        snake->direction = 'U';
    else if (ch == 's' && (snake->direction != 'U' || snake->length == 1))
        snake->direction = 'D';
    else if (ch == 'a' && (snake->direction != 'R' || snake->length == 1))
        snake->direction = 'L';
    else if (ch == 'd' && (snake->direction != 'L' || snake->length == 1))
        snake->direction = 'R';
}

int occupiesCell(const Snake *snake, int x, int y)
{
    for (int i = 0; i < snake->length; i++)
    {
        if (snake->bodyX[i] == x && snake->bodyY[i] == y)
            return 1;
    }
    return 0;
}

/* Returns -1 on collision, 1 when food is eaten, otherwise 0. */
int moveSnake(Snake *snake, int foodX, int foodY)
{
    int x = snake->bodyX[0];
    int y = snake->bodyY[0];

    if (snake->direction == 'R') x++;
    else if (snake->direction == 'L') x--;
    else if (snake->direction == 'U') y--;
    else if (snake->direction == 'D') y++;

    if (x <= 0 || x >= COLS - 1 || y <= 0 || y >= ROWS - 1)
        return -1;

    int grow = (x == foodX && y == foodY);
    if (grow && snake->length == MAX_LENGTH)
        return -1;

    /* The tail moves away unless the snake grows. */
    for (int i = 0; i < snake->length - !grow; i++)
    {
        if (snake->bodyX[i] == x && snake->bodyY[i] == y)
            return -1;
    }

    if (grow) snake->length++;
    for (int i = snake->length - 1; i > 0; i--)
    {
        snake->bodyX[i] = snake->bodyX[i - 1];
        snake->bodyY[i] = snake->bodyY[i - 1];
    }
    snake->bodyX[0] = x;
    snake->bodyY[0] = y;
    return grow;
}
