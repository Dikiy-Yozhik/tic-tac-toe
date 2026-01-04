#include "minimax.hpp"

static const char EMPTY = ' ';

static char opponent(char s) {
    return (s == 'X') ? 'O' : 'X';
}

static int evaluate_terminal(const Board& b, char aiSym) {
    char w = b.check_winner();
    if (w == aiSym) return 10;
    if (w == opponent(aiSym)) return -10;
    return 0;
}

// Делаем "копию" доски через публичный интерфейс get/set
static Board make_board_with_move(const Board& b, int r, int c, char sym) {
    Board nb;
    for (int rr = 0; rr < 3; ++rr) {
        for (int cc = 0; cc < 3; ++cc) {
            char v = b.get(rr, cc);
            if (v != EMPTY) nb.set(rr, cc, v);
        }
    }
    nb.set(r, c, sym);
    return nb;
}

static int minimax(const Board& b, char aiSym, bool maximizing, int depth) {
    int score = evaluate_terminal(b, aiSym);
    if (score == 10)  return score - depth; // быстрее выиграть
    if (score == -10) return score + depth; // дольше проигрывать

    if (b.is_full()) return 0;

    char cur = maximizing ? aiSym : opponent(aiSym);

    int best = maximizing ? -100000 : 100000;

    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (!b.is_move_valid(r, c)) continue;

            Board nb = make_board_with_move(b, r, c, cur);
            int val = minimax(nb, aiSym, !maximizing, depth + 1);

            if (maximizing) {
                if (val > best) best = val;
            } else {
                if (val < best) best = val;
            }
        }
    }
    return best;
}

Move find_best_move(const Board& board, char aiSym) {
    int bestVal = -100000;
    Move best{-1, -1};

    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (!board.is_move_valid(r, c)) continue;

            Board nb = make_board_with_move(board, r, c, aiSym);
            int moveVal = minimax(nb, aiSym, false, 0);

            if (moveVal > bestVal) {
                bestVal = moveVal;
                best = Move{r, c};
            }
        }
    }

    // На всякий случай (если доска полная)
    if (best.r == -1) return Move{0, 0};
    return best;
}
