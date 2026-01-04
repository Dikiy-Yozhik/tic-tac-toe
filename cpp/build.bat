@echo off
g++ -std=c++17 -I. -Icore/inc -Iui -IAI ^
 main.cpp ^
 core\src\board.cpp ^
 core\src\game.cpp ^
 AI\minimax.cpp ^
 ui\CLI.cpp ^
 -o tic-tac-toe.exe