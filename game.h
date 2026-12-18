#ifndef GAME_H
#define GAME_H

#include "snake.h"

int generateFood(int *foodX, int *foodY, const Snake *snake);
int runGame(void);

#endif
