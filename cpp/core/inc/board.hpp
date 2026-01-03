#ifndef BOARD
#define BOARD

class Board {
    char g_[3][3];
public:
    Board();

    bool is_move_valid(int r, int c) const;
    void set(int r, int c, char s);

    bool is_full() const;
    char check_winner() const;

    char get(int r, int c) const; 
};

#endif