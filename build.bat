@echo off
rem Build QuadStack with MinGW g++ on Windows.
rem   build.bat        build the game into build\QuadStack.exe
rem   build.bat test   build and run the rule tests
if not exist build mkdir build

if /i "%1"=="test" (
    g++ -std=c++17 -Wall -Wextra -Isrc -o build\tests.exe tests\test_game.cpp src\Block.cpp src\Board.cpp src\Game.cpp src\SoundManager.cpp -lwinmm || exit /b 1
    build\tests.exe
    exit /b %errorlevel%
)

g++ -std=c++17 -O2 -Wall -Wextra -static -o build\QuadStack.exe src\Block.cpp src\Board.cpp src\Game.cpp src\Console.cpp src\Renderer.cpp src\main.cpp src\SoundManager.cpp -lwinmm || exit /b 1

rem Copy sound files next to the exe so the game finds them when run from build\
if not exist build\assets mkdir build\assets
xcopy /E /I /Y assets build\assets >nul

echo Built build\QuadStack.exe
