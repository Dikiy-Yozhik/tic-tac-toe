#include <iostream>
#include <string>

#include "../inc/game.hpp"
#include "../inc/human_player.hpp"
#include "../../ui/CLI.hpp"

using namespace std;

static void switch_active(Player*& active, Player*& other) {
    Player* tmp = active;
    active = other;
    other = tmp;
}

void start_human_game() {
    HumanPlayer p1('X');
    HumanPlayer p2('O');

    int t = start_game(p1, p2);
    if (t != 0) {
        cout << "can't start game" << endl;
    }
}

void start_bot_game() {
    // Пока бот не подключён: просто игра как vs human, но через этот пункт меню.
    HumanPlayer p1('X');
    HumanPlayer p2('O');

    int t = start_game(p1, p2);
    if (t != 0) {
        cout << "can't start game" << endl;
    }
}

int start_game(Player& A, Player& B) {
    Board board;
    GameState state = GameState::Playing;

    int first = show_character_choice();
    Player* active = (first == 2) ? &B : &A;
    Player* other  = (first == 2) ? &A : &B;

    while (state == GameState::Playing) {
        clear_screen();
        show_board(board);

        process_turn(board, *active);

        const char w = board.check_winner();
        if (w == 'X' || w == 'O') {
            state = GameState::Win;
            clear_screen();
            show_board(board);
            show_result_win(w);
            break;
        }

        if (board.is_full()) {
            state = GameState::Draw;
            clear_screen();
            show_board(board);
            show_result_draw();
            break;
        }

        switch_active(active, other);
    }

    if (play_again(A, B)) {
        return start_game(A, B);
    }
    return 0;
}

void process_turn(Board& board, Player& player) {
    while (true) {
        Move m = player.choose_move(board);

        if (!board.is_move_valid(m.r, m.c)) {
            show_invalid_move();
            continue;
        }
        board.set(m.r, m.c, player.symbol());
        break;
    }
}

bool play_again(Player&, Player&) {
    while (true) {
        cout << "\nPlay again? (y/n): ";
        string choice;
        getline(cin, choice);

        if (choice == "y" || choice == "Y") return true;
        if (choice == "n" || choice == "N") return false;

        show_unknown_command();
    }
}
