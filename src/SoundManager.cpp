#include "SoundManager.h"

#ifdef _WIN32
#include <windows.h>
#include <mmsystem.h>

bool SoundManager::muted = false;

static void mci(const std::string& cmd) {
    mciSendStringA(cmd.c_str(), nullptr, 0, nullptr);
}

void SoundManager::init() {
    const char* names[] = {"move", "rotate", "drop", "clear", "tetris", "levelup", "gameover"};
    for (const char* n : names)
        mci(std::string("open \"assets/audio/") + n + ".wav\" type waveaudio alias " + n);
    mci("open \"assets/audio/music.mp3\" type mpegvideo alias music");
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

#endif
