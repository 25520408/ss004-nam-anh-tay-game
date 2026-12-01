#include "Console.h"
#include <windows.h>
#include <conio.h>
#include <cstdio>
#include <cstdlib>
#include <cwchar>

#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif

namespace {

bool trueColor = false;   // true neu console nhan ma mau 24-bit (ANSI)

// Trang thai cua so luc mo game, de tra lai khi thoat (vd. chay tu PowerShell).
CONSOLE_SCREEN_BUFFER_INFO savedBuffer = {};
CONSOLE_FONT_INFOEX savedFont = {};
DWORD savedInMode = 0;
LONG savedStyle = 0;
bool saved = false;

HANDLE out() { return GetStdHandle(STD_OUTPUT_HANDLE); }

// Bang mau o Muc 3.8 cua bao cao (thiet ke Figma cua Minh Thanh).
unsigned rgbOf(int color) {
    switch (color) {
        case BLACK:        return 0x0F1020;   // nen game
        case BOARD_BG:     return 0x1A1B2E;   // nen ban choi
        case GRID:         return 0x2E3050;   // luoi
        case GRAY:         return 0x5A5C70;   // vien, khoi xam khi thua
        case LIGHT_GRAY:   return 0x9A9CB8;   // chu phu
        case WHITE:        return 0xF2F2F2;   // chu chinh
        case LIGHT_AQUA:   return 0x33D6FF;   // I
        case YELLOW:       return 0xFFD23F;   // O, nut dang chon
        case LIGHT_PURPLE: return 0xB266FF;   // T
        case LIGHT_GREEN:  return 0x4CD964;   // S
        case LIGHT_RED:    return 0xFF4D6D;   // Z
        case LIGHT_BLUE:   return 0x3D7BFF;   // J
        case ORANGE:       return 0xFF9F1C;   // L
        case RED:          return 0xC9304A;   // hop THUA ROI!
        case BLUE:         return 0x1F3A93;
        case GREEN:        return 0x2E9E48;
        case AQUA:         return 0x1F8FAF;
        case PURPLE:       return 0x7A3FB8;
        default:           return 0xF2F2F2;
    }
}

// Mau thay the khi console chi co 16 mau.
int legacyOf(int color) {
    if (color == BOARD_BG) return BLACK;
    if (color == GRID) return GRAY;
    return color;
}

void fixWindow() {
    HANDLE h = out();
    HANDLE in = GetStdHandle(STD_INPUT_HANDLE);
    savedFont.cbSize = sizeof savedFont;
    saved = GetConsoleScreenBufferInfo(h, &savedBuffer) && GetCurrentConsoleFontEx(h, FALSE, &savedFont);
    GetConsoleMode(in, &savedInMode);

    // Tat che do boi den bang chuot (QuickEdit): bam chuot vao cua so se lam game dung lai.
    SetConsoleMode(in, (savedInMode | ENABLE_EXTENDED_FLAGS) & ~(DWORD)ENABLE_QUICK_EDIT_MODE);

    // Font Consolas co dinh de o vuong va chu tieng Viet hien dep.
    CONSOLE_FONT_INFOEX font = {};
    font.cbSize = sizeof font;
    font.dwFontSize.Y = 20;
    font.FontFamily = FF_DONTCARE;
    font.FontWeight = FW_NORMAL;
    wcscpy(font.FaceName, L"Consolas");
    SetCurrentConsoleFontEx(h, FALSE, &font);

    // Bo dem bang dung kich thuoc cua so: khong con thanh cuon.
    SMALL_RECT tiny = { 0, 0, 1, 1 };
    SetConsoleWindowInfo(h, TRUE, &tiny);
    COORD size = { (SHORT)console::COLS, (SHORT)console::ROWS };
    SetConsoleScreenBufferSize(h, size);
    SMALL_RECT win = { 0, 0, (SHORT)(console::COLS - 1), (SHORT)(console::ROWS - 1) };
    SetConsoleWindowInfo(h, TRUE, &win);
    SetConsoleScreenBufferSize(h, size);   // goi lai: lan dau co the that bai khi cua so dang lon hon bo dem

    // Khong cho keo gian hay phong to cua so.
    HWND wnd = GetConsoleWindow();
    if (wnd) {
        savedStyle = GetWindowLong(wnd, GWL_STYLE);
        SetWindowLong(wnd, GWL_STYLE, savedStyle & ~(WS_MAXIMIZEBOX | WS_SIZEBOX));
        ShowScrollBar(wnd, SB_BOTH, FALSE);
    }
}

}

namespace console {

void init() {
    SetConsoleOutputCP(CP_UTF8);       // in duoc tieng Viet co dau
    // Gom ca khung hinh vao bo dem roi moi gui ra console mot lan (xem sleepMs), thay vi
    // goi console cho tung ky tu: ve nhanh hon nhieu, het giat khi bam phim.
    setvbuf(stdout, nullptr, _IOFBF, 1 << 16);
    DWORD mode = 0;
    if (GetConsoleMode(out(), &mode) && SetConsoleMode(out(), mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING))
        trueColor = true;
    fixWindow();
    CONSOLE_CURSOR_INFO info = { 1, FALSE };
    SetConsoleCursorInfo(out(), &info);
    SetConsoleTitleA("QuadStack");
    clear();
}

// fflush truoc khi doi vi tri hay mau, de chu da in khong bi to nham mau moi.
void gotoXY(int x, int y) {
    if (trueColor) {                   // ma ANSI: di chuyen con tro ma khong phai xa bo dem
        printf("\x1b[%d;%dH", y + 1, x + 1);
        return;
    }
    fflush(stdout);
    COORD pos = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(out(), pos);
}

void setColor(int background, int foreground) {
    if (trueColor) {
        setRgb(rgbOf(background), rgbOf(foreground));
        return;
    }
    fflush(stdout);
    SetConsoleTextAttribute(out(), (WORD)((legacyOf(background) << 4) | legacyOf(foreground)));
}

bool hasTrueColor() { return trueColor; }

unsigned rgb(int color) { return rgbOf(color); }

void setRgb(unsigned b, unsigned f) {
    static unsigned lastB = 0xFFFFFFFF, lastF = 0xFFFFFFFF;
    if (b == lastB && f == lastF) return;   // mau khong doi thi khong in lai ma mau
    lastB = b;
    lastF = f;
    printf("\x1b[48;2;%u;%u;%um\x1b[38;2;%u;%u;%um",
           b >> 16, (b >> 8) & 0xFF, b & 0xFF, f >> 16, (f >> 8) & 0xFF, f & 0xFF);
}

void resetColor() { setColor(BLACK, LIGHT_GRAY); }

void clear() {
    resetColor();
    if (trueColor) {                   // xoa ca man hinh bang mau nen #0F1020
        printf("\x1b[2J\x1b[H");
        fflush(stdout);
    } else {
        system("cls");
    }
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
        case 'm': case 'M': return KEY_MUTE;
        case '\r':          return KEY_ENTER;
        default:            return KEY_OTHER;
    }
}

void sleepMs(int ms) {
    fflush(stdout);                    // gui khung hinh vua ve ra man hinh
    Sleep(ms);
}

void restore() {
    if (trueColor) printf("\x1b[0m");
    fflush(stdout);
    HANDLE h = out();
    SetConsoleMode(GetStdHandle(STD_INPUT_HANDLE), savedInMode);
    if (saved) {
        SetCurrentConsoleFontEx(h, FALSE, &savedFont);
        SetConsoleScreenBufferSize(h, savedBuffer.dwSize);
        SetConsoleWindowInfo(h, TRUE, &savedBuffer.srWindow);
        SetConsoleTextAttribute(h, savedBuffer.wAttributes);
    }
    HWND wnd = GetConsoleWindow();
    if (wnd && savedStyle) SetWindowLong(wnd, GWL_STYLE, savedStyle);
    CONSOLE_CURSOR_INFO info = { 25, TRUE };
    SetConsoleCursorInfo(h, &info);
    system("cls");
}

}
