#pragma once
#include <vector>
#include "Game.h"

// Ve cac man hinh theo thiet ke o Muc 3.8 cua bao cao: menu, huong dan, diem cao,
// man choi (phim ben trai, ban choi o giua, thong tin ben phai) va man thua.
namespace renderer {
    const int MENU_ITEMS = 4;   // Bat dau, Diem cao, Huong dan, Thoat

    void drawMenu(int selected);
    void drawHelp();
    void drawHighScore(int best);
    void drawGame(const Game& game, int best, bool levelBanner);
    void drawClearFlash(const Board& before, const std::vector<int>& rows);
    void drawGreyOut(const Game& game, int fromRow);    // cac hang tu fromRow tro xuong to xam
    void drawGameOverFade(const Game& game);
    void drawGameOverOpen();
    void drawGameOverRecord(bool newRecord, int best, bool blinkOn);
    void drawGameOverButtons(int selected);
    void drawGameOver(const Game& game, bool newRecord, int selected,
                   int best = 0, bool blinkOn = true);
}
