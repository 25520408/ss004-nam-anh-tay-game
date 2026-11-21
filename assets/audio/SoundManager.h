#pragma once
#include <string>

class SoundManager {
public:
    static void init();                         // mở sẵn tất cả file âm thanh
    static void play(const std::string& name);  // phát hiệu ứng (không chặn game)
    static void playMusic();                    // nhạc nền, 