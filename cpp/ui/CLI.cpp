#include "CLI.hpp"
#include <iostream>
#include <string>
#include <limits>
#include <iomanip>
#include <cstdlib>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

void clear_screen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void show_game_title() {
    cout << green(R"(
 _______ _      _______         _______             
|__   __(_)    |__   __|       |__   __|       
   | |   _  ___   | | __ _  ___   | | ___   ___ 
   | |  | |/ __|  | |/ _` |/ __|  | |/ _ \ / _ \
   | |  | | (__   | | (_| | (__   | | (_) |  __/
   |_|  |_|\___|  |_|\__,_|\___|  |_|\___/ \___|
)") << endl;
}

void show_hello_menu() {
    clear_screen();
    show_game_title();
    
    cout << "\n" << string(40, '=') << "\n";
    cout << "        MAIN MENU\n";
    cout << string(40, '=') << "\n\n";
    
    cout << "1. Play vs Human (2 players)\n";
    cout << "2. Play vs Bot\n";
    cout << "3. Help & Instructions\n";
    cout << "\nType 'quit' to exit the game\n";
    cout << "\n" << string(40, '-') << "\n";
}

void show_goodbye() {
    clear_screen();
    cout << green(R"(
  _____                 _ _               
 / ____|               | | |              
| |  __  ___   ___   __| | |__  _   _  ___ 
| | |_ |/ _ \ / _ \ / _` | '_ \| | | |/ _ \
| |__| | (_) | (_) | (_| | |_) | |_| |  __/
 \_____|\___/ \___/ \__,_|_.__/ \__, |\___|
                                __/  |     
                                |___/      
    
    Thank you for playing!
)") << endl;
}

void show_unknown_command() {
    cout << "\n❌ Unknown command! Please try again.\n";
}

void show_help() {
    clear_screen();
    cout << R"(
    ===============================
          TIC-TAC-TOE HELP
    ===============================
    
    HOW TO PLAY:
    ------------
    1. The game is played on a 3x3 grid.
    2. Players take turns placing their mark (X or O).
    3. First player to get 3 in a row wins!
    
    CELL NUMBERS:
    -------------
       1 | 2 | 3
      ---+---+---
       4 | 5 | 6
      ---+---+---
       7 | 8 | 9
    
    To make a move, enter the number (1-9)
    corresponding to the cell you want.
    
    GAME MODES:
    -----------
    1. VS Human: Play with a friend
    2. VS Bot: Play against computer AI
    
    COMMANDS:
    ---------
    - During game: Enter 1-9 to make a move
    - Type 'quit' to exit to main menu
    - Type 'help' to see this message
    
    ===============================
    )";
    wait_for_enter();
}

void wait_for_enter() {
    cout << "\nPress Enter to continue...";
    string tmp;
    getline(cin, tmp);
}

void print_divider() {
    cout << string(40, '-') << endl;
}

static char cell_char(const Board& b, int r, int c) {
    char v = b.get(r, c);
    return (v == ' ') ? '.' : v;
}

void show_board(const Board& board) {
    cout << "\n";
    for (int r = 0; r < 3; ++r) {
        cout << " ";
        for (int c = 0; c < 3; ++c) {
            cout << colorize(board.get(r, c));
            if (c < 2) cout << " | ";
        }
        cout << "\n";
        if (r < 2) cout << "---+---+---\n";
    }
    cout << "\n";
}

int show_character_choice() {
    while (true) {
        cout << "Who goes first?\n";
        cout << "1. Player A (X)\n";
        cout << "2. Player B (X)\n";
        cout << ">";
        string s;
        getline(cin, s);
        if (s == "1") return 1;
        if (s == "2") return 2;
        show_unknown_command();
    }
}

void show_result_win(char winner) {
    cout << "\nWinner: " << winner << "\n";
}

void show_result_draw() {
    cout << "\nDraw!\n";
}

void show_invalid_move() {
    cout << "\nInvalid move. Try again.\n";
}

void show_invalid_input() {
    cout << "\nInvalid input. Please enter two numbers: row col\n";
}

void enable_ansi_colors() {
#ifdef _WIN32
    // Включаем ANSI в Windows Terminal/новой консоли
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut == INVALID_HANDLE_VALUE) return;

    DWORD dwMode = 0;
    if (!GetConsoleMode(hOut, &dwMode)) return;

    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
#endif
}

static const char* CLR_RESET = "\x1b[0m";
static const char* CLR_RED   = "\x1b[31m";
static const char* CLR_BLUE  = "\x1b[34m";
static const char* CLR_GREEN = "\x1b[32m";

std::string colorize(char s) {
    if (s == 'X') return std::string(CLR_BLUE) + "X" + CLR_RESET;
    if (s == 'O') return std::string(CLR_RED)  + "O" + CLR_RESET;
    if (s == ' ') return ".";
    return std::string(1, s);
}

std::string green(const std::string& s) {
    return std::string(CLR_GREEN) + s + CLR_RESET;
}
