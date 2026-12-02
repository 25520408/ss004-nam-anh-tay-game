#pragma once
#include <string>

// Am thanh cua game: hieu ung (.wav) va nhac nen (.mp3).
// Chi chay that tren Windows (MCI, can -lwinmm); tren he khac la ham rong.
class SoundManager {
public:
    static void init();                          // mo cac file am thanh, goi 1 lan dau main()
    static void play(const std::string& name);   // phat hieu ung: move, rotate, drop, clear, tetris, levelup, gameover
    static void playMusic();                     // bat nhac nen tu dau (lap lai)
    static void stopMusic();                     // tat nhac nen
    static void toggleMute();                    // phim M: tat / bat toan bo am thanh
    static bool isMuted();
    static void shutdown();                      // dong cac file, goi truoc khi thoat

private:
    static bool muted;
};
