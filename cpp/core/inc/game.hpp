#ifndef GAME
#define GAME

#include "player.hpp"
#include "board.hpp"
#include "game_state.hpp" 

// Основные игровые функции
void start_human_game();
void start_bot_game();

// Внутренние функции
int start_game(Player& A, Player& B);
void process_turn(Board& board, Player& player);
bool play_again(Player& A, Player& B);

#endif