#ifndef CLI
#define CLI

#include <string>
#include "../core/inc/board.hpp"

// Меню
void show_hello_menu();
void show_goodbye();
void show_unknown_command();
void show_help();
void show_game_title();

// Игра (UI)
int  show_character_choice();
void show_board(const Board& board);
void show_result_win(char winner);
void show_result_draw();
void show_invalid_move();
void show_invalid_input();

// Утилиты
void clear_screen();
void wait_for_enter();
void print_divider();
void print_centered(const std::string& text);

// Цвета
void enable_ansi_colors();
std::string colorize(char s);
std::string green(const std::string& s);

#endif