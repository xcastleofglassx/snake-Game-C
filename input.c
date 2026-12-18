#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <signal.h>
#include <errno.h>
#include <stdio.h>
#include "input.h"

static struct termios original;
static int originalFlags;
static int active;
static volatile sig_atomic_t stopped;

static void requestStop(int sig)
{
    (void)sig;
    stopped = 1;
}

int initInput(void)
{
    struct termios movement;
    struct sigaction action = {0};
    action.sa_handler = requestStop;
    sigemptyset(&action.sa_mask);
    if (sigaction(SIGINT, &action, NULL) == -1 ||
        sigaction(SIGTERM, &action, NULL) == -1)
        return -1;
    if (tcgetattr(STDIN_FILENO, &original) == -1)
        return -1;
    originalFlags = fcntl(STDIN_FILENO, F_GETFL);
    if (originalFlags == -1)
        return -1;
    movement = original;
    movement.c_lflag &= ~(ICANON | ECHO);
    if (tcsetattr(STDIN_FILENO, TCSANOW, &movement) == -1)
        return -1;
    active = 1;
    if (fcntl(STDIN_FILENO, F_SETFL, originalFlags | O_NONBLOCK) == -1)
    {
        int saved = errno;
        resetInput();
        errno = saved;
        return -1;
    }
    return 0;
}

void resetInput(void)
{
    if (active)
    {
        if (tcsetattr(STDIN_FILENO, TCSANOW, &original) == -1)
            perror("tcsetattr");
        if (fcntl(STDIN_FILENO, F_SETFL, originalFlags) == -1)
            perror("fcntl");
        active = 0;
    }
}

int readInput(void)
{
    unsigned char ch;
    ssize_t count = read(STDIN_FILENO, &ch, 1);
    if (count == 1) return ch;
    if (count == 0 || (errno != EAGAIN && errno != EWOULDBLOCK && errno != EINTR))
        stopped = 1;
    return -1;
}

int stopRequested(void)
{
    return stopped;
}
