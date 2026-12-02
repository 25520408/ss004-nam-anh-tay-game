#include <chrono>
#include <ctime>
#include <fstream>
#include <vector>
#include "Console.h"
#include "Game.h"
#include "Renderer.h"
#include "SoundManager.h"

namespace {

const char* HIGHSCORE_FILE = "highscore.txt";
const int FLASH_MS = 200;        // hang bi xoa nhay trang 0,2 giay
const int BANNER_MS = 1000;      // chu "CAP N!" hien 1 giay
const int GREY_STEP_MS = 50;     // (khong con dung: man thua da doi sang lop phu mo)
const int BLINK_MS = 450;        // MOI: khung "KY LUC MOI!" nhap nhay moi 0,45 giay

long long nowMs() {
    using namespace std::chrono;
    return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
}

int loadBest() {
    std::ifstream in(HIGHSCORE_FILE);
    int best = 0;
    in >> best;
    return best;
}

void saveBest(int best) {
    std::ofstream(HIGHSCORE_FILE) << best;
}

Key waitKey() {
    Key key;
    while ((key = console::readKey()) == KEY_NONE) console::sleepMs(20);
    return key;
}

// Man thua. Tra ve true neu chon "Choi lai", false neu chon "Ve menu".
bool gameOver(const Game& game, int& best) {
    // Ky luc: so sanh voi ky luc CU, chi ghi file khi pha ky luc.
    int oldBest = best;
    bool newRecord = game.getScore() > oldBest;
    if (newRecord) {
        best = game.getScore();
        saveBest(best);
    }

    // Hieu ung: lop phu #0F1020 70% (thay cho vong drawGreyOut cu), roi hop ket qua mo ra.
    renderer::drawGameOverFade(game);
    renderer::drawGameOverOpen();
    while (console::readKey() != KEY_NONE) {}   // bo phim dang bam do luc thua

    int selected = 0;   // "Choi lai" duoc chon san
    bool blink = true;
    long long lastBlink = nowMs();
    renderer::drawGameOver(game, newRecord, selected, oldBest, blink);

    while (true) {
        Key key = console::readKey();
        int before = selected;

        if (key == KEY_LEFT)                                selected = 0;
        else if (key == KEY_RIGHT)                          selected = 1;
        else if (key == KEY_ROTATE || key == KEY_SOFT_DROP) selected = 1 - selected;
        else if (key == KEY_ENTER)   return selected == 0;
        else if (key == KEY_RESTART) return true;
        else if (key == KEY_QUIT)    return false;

        if (selected != before)
            renderer::drawGameOverButtons(selected);          // chi ve lai 2 nut

        if (newRecord && nowMs() - lastBlink >= BLINK_MS) {   // nhap nhay khung ky luc
            blink = !blink;
            lastBlink = nowMs();
            renderer::drawGameOverRecord(newRecord, oldBest, blink);
        }
        console::sleepMs(20);
    }
}

// Choi den khi nguoi choi ve menu.
void play(Game& game, int& best) {
    game.reset();
    SoundManager::playMusic();   // AM THANH: vao van choi thi bat nhac nen
    console::clear();
    long long lastFall = nowMs();
    long long bannerUntil = 0;
    int lastLevel = 1;
    bool redraw = true;

    while (true) {
        Key key = console::readKey();
        if (key == KEY_QUIT) {
            SoundManager::stopMusic();   // AM THANH: ve menu thi tat nhac nen
            return;
        }

        switch (key) {
            case KEY_RESTART:   game.reset(); SoundManager::playMusic(); lastLevel = 1; bannerUntil = 0; lastFall = nowMs(); break;
            case KEY_PAUSE:     game.togglePause(); break;
            case KEY_MUTE:      SoundManager::toggleMute(); break;   // AM THANH: phim M
            case KEY_LEFT:      if (game.moveLeft())  SoundManager::play("move");   break;
            case KEY_RIGHT:     if (game.moveRight()) SoundManager::play("move");   break;
            case KEY_ROTATE:    if (game.rotate())    SoundManager::play("rotate"); break;
            case KEY_SOFT_DROP: game.softDrop(); lastFall = nowMs(); break;
            case KEY_HARD_DROP:
                if (!game.isOver() && !game.isPaused()) SoundManager::play("drop");
                game.hardDrop();
                lastFall = nowMs();
                break;
            default: break;
        }
        if (key != KEY_NONE) redraw = true;

        if (!game.isOver() && !game.isPaused() && nowMs() - lastFall >= game.fallDelay()) {
            game.tick();
            lastFall = nowMs();
            redraw = true;
        }

        Board before;
        std::vector<int> rows;
        if (game.takeClearFlash(before, rows)) {
            SoundManager::play(rows.size() == 4 ? "tetris" : "clear");   // AM THANH: xoa 4 hang = tetris
            renderer::drawClearFlash(before, rows);
            console::sleepMs(FLASH_MS);
            lastFall = nowMs();
            redraw = true;
        }
        if (game.getLevel() > lastLevel) {
            lastLevel = game.getLevel();
            SoundManager::play("levelup");   // AM THANH: len cap
            bannerUntil = nowMs() + BANNER_MS;
            redraw = true;
        }
        if (bannerUntil && nowMs() >= bannerUntil) {
            bannerUntil = 0;
            redraw = true;
        }

        if (game.isOver()) {
            SoundManager::stopMusic();       // AM THANH: thua thi tat nhac nen
            SoundManager::play("gameover");  // va phat tieng thua
            renderer::drawGame(game, best, false);
            if (!gameOver(game, best)) return;
            game.reset();
            SoundManager::playMusic();   // AM THANH: choi lai thi bat lai nhac nen
            console::clear();
            lastLevel = 1;
            bannerUntil = 0;
            lastFall = nowMs();
            redraw = true;
            continue;
        }

        if (redraw) {
            renderer::drawGame(game, best, bannerUntil != 0);
            redraw = false;
        }
        console::sleepMs(10);
    }
}

}

int main() {
    console::init();
    SoundManager::init();   // AM THANH: mo cac file am thanh mot lan duy nhat
    Game game((unsigned)std::time(nullptr));
    int best = loadBest();
    int selected = 0;

    console::clear();
    renderer::drawMenu(selected);
    while (true) {
        Key key = waitKey();
        if (key == KEY_ROTATE)    selected = (selected + renderer::MENU_ITEMS - 1) % renderer::MENU_ITEMS;
        if (key == KEY_SOFT_DROP) selected = (selected + 1) % renderer::MENU_ITEMS;
        if (key == KEY_MUTE)      SoundManager::toggleMute();   // AM THANH: phim M o menu
        if (key == KEY_QUIT || (key == KEY_ENTER && selected == 3)) break;

        if (key == KEY_ENTER) {
            console::clear();
            if (selected == 0)      play(game, best);
            else if (selected == 1) { renderer::drawHighScore(best); waitKey(); }
            else if (selected == 2) { renderer::drawHelp(); waitKey(); }
            console::clear();
        }
        renderer::drawMenu(selected);
    }

    SoundManager::shutdown();   // AM THANH: dong cac file am thanh truoc khi thoat
    console::restore();
    return 0;
}
