#pragma once
#include "Game.h"

// Ve 3 man hinh: menu, man choi (kem bang diem, khoi tiep theo) va man thua.
namespace renderer {
    void drawMenu();
    void drawGame(const Game& game);
}
