#ifndef HUMAN_PLAYER_HPP
#define HUMAN_PLAYER_HPP

#include <iostream>
#include <limits>

#include "player.hpp"
#include "../../ui/CLI.hpp"

class HumanPlayer : public Player {
    char sym_;
public:
    explicit HumanPlayer(char s) : sym_(s) {}

    char symbol() const override { return sym_; }

    Move choose_move(const Board&) override {
        while (true) {
            std::cout << "Player '" << sym_ << "', enter row and col (1-3 1-3): ";
            int r = 0, c = 0;

            if (!(std::cin >> r >> c)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                show_invalid_input();
                continue;
            }
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            return Move{r - 1, c - 1};
        }
    }
};

#endif