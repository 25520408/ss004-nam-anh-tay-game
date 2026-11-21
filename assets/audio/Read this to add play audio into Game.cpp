Gắn âm thanh vào game, đặt tại chỗ tương ứng trong Game.cpp:

Vào game
SoundManager::init(); SoundManager::playMusic();
Di chuyển trái/phải
SoundManager::play("move");
Xoay khối
SoundManager::play("rotate");
Khối chạm đáy / thả thẳng
SoundManager::play("drop");
Xoá 1–3 hàng
SoundManager::play("clear");
Xoá 4 hàng cùng lúc
SoundManager::play("tetris");
Lên cấp
SoundManager::play("levelup");
Thua
stopMusic(); play("gameover");
Thoát game
SoundManager::shutdown();