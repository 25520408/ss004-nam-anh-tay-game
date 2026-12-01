#include "SoundManager.h"

bool SoundManager::muted = false;

#ifdef _WIN32

#include <windows.h>
#include <mmsystem.h>

namespace {

bool musicWanted = false;   // nhac nen dang "duoc yeu cau" bat (dang trong van choi)

void mci(const std::string& command) {
    mciSendStringA(command.c_str(), nullptr, 0, nullptr);
}

// Duong dan tuyet doi: <thu muc chua .exe>\assets\audio\<file>
std::string audioPath(const char* file) {
    char buf[MAX_PATH];
    DWORD len = GetModuleFileNameA(nullptr, buf, MAX_PATH);
    std::string dir(buf, len);
    size_t slash = dir.find_last_of("\\/");
    dir = (slash == std::string::npos) ? "" : dir.substr(0, slash + 1);
    return dir + "assets\\audio\\" + file;
}

void startMusic() {
    mci("seek music to start");
    mci("play music repeat");
}

}

void SoundManager::init() {
    struct Sfx { const char* alias; const char* file; };
    const Sfx sfx[] = {
        {"move", "sfx_move.wav"}, {"rotate", "sfx_rotate.wav"}, {"drop", "sfx_drop.wav"},
        {"clear", "sfx_line_clear.wav"}, {"tetris", "sfx_tetris.wav"},
        {"levelup", "sfx_level_up.wav"}, {"gameover", "sfx_game_over.wav"},
    };
    for (const Sfx& s : sfx)
        mci("open \"" + audioPath(s.file) + "\" type waveaudio alias " + s.alias);
    mci("open \"" + audioPath("music_main.mp3") + "\" type mpegvideo alias music");
}

void SoundManager::play(const std::string& name) {
    if (muted) return;
    mci("play " + name + " from 0");
}

void SoundManager::playMusic() {
    musicWanted = true;
    if (!muted) startMusic();
}

void SoundManager::stopMusic() {
    musicWanted = false;
    mci("stop music");
}

void SoundManager::toggleMute() {
    muted = !muted;
    if (muted) {
        mci("stop music");
    } else if (musicWanted) {
        startMusic();
    }
}

bool SoundManager::isMuted() { return muted; }

void SoundManager::shutdown() {
    mci("close all");
}

#else

// Khong phai Windows (vi du CI Ubuntu): khong phat gi, chi giu trang thai tat tieng.
void SoundManager::init() {}
void SoundManager::play(const std::string&) {}
void SoundManager::playMusic() {}
void SoundManager::stopMusic() {}
void SoundManager::toggleMute() { muted = !muted; }
bool SoundManager::isMuted() { return muted; }
void SoundManager::shutdown() {}

#endif
