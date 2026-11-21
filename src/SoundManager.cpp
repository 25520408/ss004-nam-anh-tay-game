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
