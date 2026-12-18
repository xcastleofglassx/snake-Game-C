#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "game.h"
#include "input.h"

#define FRAME_DELAY_NS 200000000L

int generateFood(int *foodX, int *foodY, const Snake *snake)
{
    int freeCells = MAX_LENGTH - snake->length;
    if (freeCells <= 0) return 0;

    int choice = rand() % freeCells;
    for (int y = 1; y < ROWS - 1; y++)
    {
        for (int x = 1; x < COLS - 1; x++)
        {
            if (!occupiesCell(snake, x, y))
            {
                if (choice == 0)
                {
                    *foodX = x;
                    *foodY = y;
                    return 1;
                }
                choice--;
            }
        }
    }
    return 0;
}

static void drawGame(const Snake *snake, int foodX, int foodY, int score)
{
    char board[ROWS][COLS];
    initboard(board);
    if (foodX > 0 && foodY > 0)
        board[foodY][foodX] = '*';
    for (int i = 1; i < snake->length; i++)
        board[snake->bodyY[i]][snake->bodyX[i]] = 'o';
    board[snake->bodyY[0]][snake->bodyX[0]] = 'O';
    printboard(board);
    printf("\n\t SCORE: %d\nWASD: move | Q: quit\n", score);
    fflush(stdout);
}

int runGame(void)
{
    Snake snake;
    initSnake(&snake);
    srand((unsigned int)time(NULL));
    int foodX, foodY;
    int score = 0;
    int won = 0;
    int gameOver = 0;
    const struct timespec delay = {0, FRAME_DELAY_NS};
    generateFood(&foodX, &foodY, &snake);

    if (initInput() == -1)
    {
        perror("Cannot initialize terminal");
        return EXIT_FAILURE;
    }
    atexit(resetInput);
    drawGame(&snake, foodX, foodY, score);

    while (!stopRequested())
    {
        nanosleep(&delay, NULL);
        if (stopRequested()) break;
        int ch = readInput();
        if (ch == 'q' || ch == 'Q' || stopRequested()) break;
        changeDirection(&snake, ch);
        int result = moveSnake(&snake, foodX, foodY);
        if (result == -1)
        {
            gameOver = 1;
            break;
        }
        if (result == 1)
        {
            score++;
            if (!generateFood(&foodX, &foodY, &snake))
            {
                won = 1;
                drawGame(&snake, -1, -1, score);
                break;
            }
        }
        drawGame(&snake, foodX, foodY, score);
    }
    resetInput();
    if (won) printf("\nYOU WIN!\n");
    else if (gameOver) printf("\nGAME OVER!\n");
    else printf("\nGame ended.\n");
    printf("Final score: %d\n", score);
    return EXIT_SUCCESS;
}
