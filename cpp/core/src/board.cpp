#include "../inc/board.hpp"

static const int N = 3;
static const char EMPTY = ' ';

Board::Board() {
    for (int r = 0; r < N; ++r) {
        for (int c = 0; c < N; ++c) {
            g_[r][c] = EMPTY;
        }
    }
}

char Board::get(int r, int c) const {
    if (r < 0 || r >= N || c < 0 || c >= N) return '\0';
    return g_[r][c];
}

bool Board::is_move_valid(int r, int c) const {
    if (r < 0 || r >= N || c < 0 || c >= N) return false;
    return g_[r][c] == EMPTY;
}

void Board::set(int r, int c, char s) {
    if (!is_move_valid(r, c)) return;
    g_[r][c] = s;
}

bool Board::is_full() const {
    for (int r = 0; r < N; ++r) {
        for (int c = 0; c < N; ++c) {
            if (g_[r][c] == EMPTY) return false;
        }
    }
    return true;
}

char Board::check_winner() const {
    // строки
    for (int r = 0; r < N; ++r) {
        char a = g_[r][0];
        if (a != EMPTY && a == g_[r][1] && a == g_[r][2]) return a;
    }

    // столбцы
    for (int c = 0; c < N; ++c) {
        char a = g_[0][c];
        if (a != EMPTY && a == g_[1][c] && a == g_[2][c]) return a;
    }

    // диагонали
    char d = g_[0][0];
    if (d != EMPTY && d == g_[1][1] && d == g_[2][2]) return d;

    d = g_[0][2];
    if (d != EMPTY && d == g_[1][1] && d == g_[2][0]) return d;

    return EMPTY; // победителя нет
}
