#include "Console.h"
#include <windows.h>
#include <conio.h>
#include <cstdlib>

namespace console {

void init() {
    CONSOLE_CURSOR_INFO info = { 1, FALSE };
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
    SetConsoleTitleA("QuadStack");
    clear();
}

void gotoXY(int x, int y) {
    COORD pos = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

void setColor(int background, int foreground) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), (WORD)((background << 4) | foreground));
}

void resetColor() { setColor(0, 7); }

void clear() {
    resetColor();
    system("cls");
}

Key readKey() {
    if (!_kbhit()) return KEY_NONE;
    int c = _getch();
    if (c == 0 || c == 224) {          // phim mui ten gui 2 ma
        switch (_getch()) {
            case 75: return KEY_LEFT;
            case 77: return KEY_RIGHT;
            case 72: return KEY_ROTATE;
            case 80: return KEY_SOFT_DROP;
            default: return KEY_OTHER;
        }
    }
    switch (c) {
        case 'a': case 'A': return KEY_LEFT;
        case 'd': case 'D': return KEY_RIGHT;
        case 'w': case 'W': return KEY_ROTATE;
        case 'x': case 'X': case 's': case 'S': return KEY_SOFT_DROP;
        case ' ':           return KEY_HARD_DROP;
        case 'p': case 'P': return KEY_PAUSE;
        case 'r': case 'R': return KEY_RESTART;
        case 'q': case 'Q': case 27: return KEY_QUIT;
        case '\r':          return KEY_ENTER;
        default:            return KEY_OTHER;
    }
}

void sleepMs(int ms) { Sleep(ms); }

}
