#ifndef BOT_PLAYER_HPP
#define BOT_PLAYER_HPP

#include "player.hpp"
#include "../../AI/minimax.hpp"

class BotPlayer : public Player {
    char sym_;
public:
    explicit BotPlayer(char s) : sym_(s) {}

    char symbol() const override { return sym_; }

    Move choose_move(const Board& board) override {
        return find_best_move(board, sym_);
    }
};

#endif