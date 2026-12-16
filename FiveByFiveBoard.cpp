#include "FiveByFiveBoard.h"

FiveByFiveBoard::FiveByFiveBoard()
    : bgf::Board<char>(5, 5), grid(5, std::vector<char>(5, ' ')), moves(0) {}

int FiveByFiveBoard::count_three(char sym) const {
    int c = 0;
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (grid[i][j] == sym && grid[i][j + 1] == sym && grid[i][j + 2] == sym) ++c;
            if (grid[j][i] == sym && grid[j + 1][i] == sym && grid[j + 2][i] == sym) ++c;
        }
    }
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (grid[i][j] == sym && grid[i + 1][j + 1] == sym && grid[i + 2][j + 2] == sym) ++c;
            if (grid[i][j + 2] == sym && grid[i + 1][j + 1] == sym && grid[i + 2][j] == sym) ++c;
        }
    }
    return c;
}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x(), c = move.get_y();
    if (moves >= 24 || r < 0 || r >= 5 || c < 0 || c >= 5 || grid[r][c] != ' ') {
        return false;
    }
    grid[r][c] = move.get_symbol();
    ++moves;
    return true;
}

bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    if (moves < 24) return false;
    char s = player.get_symbol();
    char o = (s == 'X') ? 'O' : 'X';
    return count_three(s) > count_three(o);
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {
    (void)player;
    return moves >= 24 && count_three('X') == count_three('O');
}

std::vector<std::vector<char>> FiveByFiveBoard::get_display_matrix() const {
    return grid;
}