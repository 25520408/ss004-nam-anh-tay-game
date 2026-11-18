#include <chrono>
#include <ctime>
#include "Console.h"
#include "Game.h"
#include "Renderer.h"

namespace {

long long nowMs() {
    using namespace std::chrono;
    return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
}

// Choi den khi nguoi choi bam Q (quay ve menu).
void play(Game& game) {
    game.reset();
    console::clear();
    long long lastFall = nowMs();
    bool redraw = true;

    while (true) {
        Key key = console::readKey();
        if (key == KEY_QUIT) return;

        switch (key) {
            case KEY_RESTART:   game.reset(); lastFall = nowMs(); break;
            case KEY_PAUSE:     game.togglePause(); break;
            case KEY_LEFT:      game.moveLeft(); break;
            case KEY_RIGHT:     game.moveRight(); break;
            case KEY_ROTATE:    game.rotate(); break;
            case KEY_SOFT_DROP: game.softDrop(); lastFall = nowMs(); break;
            case KEY_HARD_DROP: game.hardDrop(); lastFall = nowMs(); break;
            default: break;
        }
        if (key != KEY_NONE) redraw = true;

        if (!game.isOver() && !game.isPaused() && nowMs() - lastFall >= game.fallDelay()) {
            game.tick();
            lastFall = nowMs();
            redraw = true;
        }

        if (redraw) {
            renderer::drawGame(game);
            redraw = false;
        }
        console::sleepMs(10);
    }
}

}

int main() {
    console::init();
    Game game((unsigned)std::time(nullptr));

    while (true) {
        renderer::drawMenu();
        Key key = KEY_NONE;
        while (key != KEY_ENTER && key != KEY_QUIT) {
            key = console::readKey();
            console::sleepMs(20);
        }
        if (key == KEY_QUIT) break;
        play(game);
    }

    console::clear();
    return 0;
}
