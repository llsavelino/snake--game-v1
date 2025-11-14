#pragma once
#ifdef _WIN32

#include <windows.h>
#include <conio.h>

#else

#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#endif

#ifdef _WIN32

void setupTerminal() {}
void restoreTerminal() {}
char getch_nonblock() { if (_kbhit()) { return _getch(); } return 0; }
void sleep_ms(int ms) { Sleep(ms); }

#else
void setupTerminal() {
    struct termios t;
    tcgetattr(STDIN_FILENO, &t);
    t.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &t);

    int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, flags | O_NONBLOCK);
}

void restoreTerminal() {
    struct termios t;
    tcgetattr(STDIN_FILENO, &t);
    t.c_lflag |= (ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &t);

    int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, flags & ~O_NONBLOCK);
}

char getch_nonblock() {
    char buf = 0;
    read(STDIN_FILENO, &buf, 1);
    return buf;
}

void sleep_ms(int ms) {
    usleep(ms * 1000);
}

#endif
