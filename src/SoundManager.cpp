#include "SoundManager.h"

#ifdef _WIN32
#include <windows.h>
#include <mmsystem.h>

bool SoundManager::muted = false;

static void mci(const std::string& cmd) {
    mciSendStringA(cmd.c_str(), nullptr, 0, nullptr);
}

// Duong dan tuyet doi: <thu muc chua .exe>\assets\audio\<file>
static std::string audioPath(const std::string& file) {
    char buf[MAX_PATH];
    DWORD n = GetModuleFileNameA(nullptr, buf, MAX_PATH);
    std::string dir;
    if (n > 0 && n < MAX_PATH) {
        dir.assign(buf, n);
        size_t pos = dir.find_last_of("\\/");
        dir = (pos == std::string::npos) ? "" : dir.substr(0, pos + 1);
    }
    return dir + "assets\\audio\\" + file;
}

void SoundManager::init() {
    struct Sfx { const char* alias; const char* file; };
    const Sfx sfx[] = {
        {"move", "sfx_move.wav"},
        {"rotate", "sfx_rotate.wav"},
        {"drop", "sfx_drop.wav"},
        {"clear", "sfx_line_clear.wav"},
        {"tetris", "sfx_tetris.wav"},
        {"levelup", "sfx_level_up.wav"},
        {"gameover", "sfx_game_over.wav"},
    };
    for (const Sfx& s : sfx)
        mci("open \"" + audioPath(s.file) + "\" type waveaudio alias " + s.alias);
    mci("open \"" + audioPath("music_main.mp3") + "\" type mpegvideo alias music");
}

void SoundManager::play(const std::string& name) {
    if (muted) return;
    mci("play " + name + " from 0");
}

void SoundManager::playMusic() { if (!muted) mci("play music repeat"); }
void SoundManager::stopMusic() { mci("stop music"); }

void SoundManager::toggleMute() {
    muted = !muted;
    if (muted) stopMusic(); else playMusic();
}

void SoundManager::shutdown() { mci("close all"); }

#else
// Khong phai Windows (vi du CI tren Ubuntu): ham rong de code van lien ket duoc
bool SoundManager::muted = false;
void SoundManager::init() {}
void SoundManager::play(const std::string&) {}
void SoundManager::playMusic() {}
void SoundManager::stopMusic() {}
void SoundManager::toggleMute() {}
void SoundManager::shutdown() {}
#endif
