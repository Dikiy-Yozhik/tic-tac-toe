#include <iostream>
#include <string>
#include <cstdlib>

#include "core/inc/game.hpp"
#include "ui/CLI.hpp"

using namespace std;

int main() {
    enable_ansi_colors();
    while (true) {
        clear_screen();
        show_hello_menu();

        string choice;
        cout << ">";
        getline(cin, choice);

        if (choice == "quit") {
            show_goodbye();
            break;
        }

        try {
            int choice_num = stoi(choice);
            if (choice_num == 2) {
                start_bot_game();
            }
            else if (choice_num == 1) {
                start_human_game();
            }
            else if (choice_num == 3) {
                show_help();
            }
            else {
                show_unknown_command();
            }
        } catch (exception e) {
            show_unknown_command();
        }

        wait_for_enter();
    }

    return 0;
}