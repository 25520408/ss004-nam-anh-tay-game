#include "SoundManager.h"
#include <windows.h>
#include <mmsystem.h>

bool SoundManager::muted = false;

static void mci(const std::string& cmd) {
    mciSendStringA(cmd.c_str(), nullptr, 0, nullptr);
}

void SoundManager::init() {
    // alias = tên gọi ngắn; file đặt trong thư mục sounds/ cạnh file .exe
    const char* names[] = {"move", "rotate", "drop", "clear", "tetris", "levelup", "gameover"};
    for (const char* n : names)
        mci(std::string("open \"sounds/") + n + ".wav\" type waveaudio alias " + n);
    mci("open \"sounds/music.mp3\" type mpegvideo alias music");
}

void SoundManager::play(const std::string& name) {
    if (muted) return;
    mci("play " + name + " from 0");   // "from 0": phát lại từ đầu dù đang kêu dở
}

void SoundManager::playMusic() { if (!muted) mci("play music repeat"); }
void SoundManager::stopMusic() { mci("stop music"); }

void SoundManager::toggleMute() {
    muted = !muted;
    muted ? stopMusic() : playMusic();
}

void SoundManager::shutdown() { mci("close all"); }