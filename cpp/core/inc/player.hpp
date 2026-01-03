#ifndef PLAYER_HPP
#define PLAYER_HPP

#include "board.hpp"

struct Move {
    int r;
    int c;
};

class Player {
public:
    virtual ~Player() = default;

    virtual char symbol() const = 0;
    virtual Move choose_move(const Board& board) = 0;
};

#endif