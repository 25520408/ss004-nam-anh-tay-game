#include "Console.h"
#include <windows.h>
#include <conio.h>
#include <cstdio>
#include <cstdlib>

namespace console {

void init() {
    SetConsoleOutputCP(CP_UTF8);       // in duoc tieng Viet co dau
    CONSOLE_CURSOR_INFO info = { 1, FALSE };
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
    SetConsoleTitleA("QuadStack");
    clear();
}

// fflush truoc khi doi vi tri hay mau, de chu da in khong bi to nham mau moi.
void gotoXY(int x, int y) {
    fflush(stdout);
    COORD pos = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

void setColor(int background, int foreground) {
    fflush(stdout);
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), (WORD)((background << 4) | foreground));
}

void resetColor() { setColor(BLACK, LIGHT_GRAY); }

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
        case 'p': case 'P': case 27: return KEY_PAUSE;   // 27 = Esc
        case 'r': case 'R': return KEY_RESTART;
        case 'q': case 'Q': return KEY_QUIT;
        case '\r':          return KEY_ENTER;
        default:            return KEY_OTHER;
    }
}

void sleepMs(int ms) { Sleep(ms); }

}
