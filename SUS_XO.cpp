#include "SUS_XO.h"

SUSBoard::SUSBoard() : bgf::Board<char>(3, 3, BLANK) {}

int SUSBoard::count_sus_through(int r, int c) const {
    static const int lines[8][3][2] = {
        {{0,0},{0,1},{0,2}}, {{1,0},{1,1},{1,2}}, {{2,0},{2,1},{2,2}},
        {{0,0},{1,0},{2,0}}, {{0,1},{1,1},{2,1}}, {{0,2},{1,2},{2,2}},
        {{0,0},{1,1},{2,2}}, {{0,2},{1,1},{2,0}}
    };
    int count = 0;
    for (const auto& line : lines) {
        bool includesMove = false;
        for (int k = 0; k < 3; ++k) {
            if (line[k][0] == r && line[k][1] == c) includesMove = true;
        }
        char a = board[line[0][0]][line[0][1]];
        char b = board[line[1][0]][line[1][1]];
        char d = board[line[2][0]][line[2][1]];
        if (includesMove && a == 'S' && b == 'U' && d == 'S') ++count;
    }
    return count;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char symbol = move.get_symbol();
    if (!in_bounds(r, c) || board[r][c] != BLANK) return false;
    if (symbol != 'S' && symbol != 'U') return false;
    board[r][c] = symbol;
    int made = count_sus_through(r, c);
    if (symbol == 'S') scoreS += made;
    else scoreU += made;
    ++n_moves;
    return true;
}

bool SUSBoard::undo_move(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    if (!in_bounds(r, c) || board[r][c] == BLANK) return false;
    char symbol = board[r][c];
    int made = count_sus_through(r, c);
    if (symbol == 'S') scoreS -= made;
    else scoreU -= made;
    board[r][c] = BLANK;
    --n_moves;
    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves != 9) return false;
    char other = player.get_symbol() == 'S' ? 'U' : 'S';
    return get_score(player.get_symbol()) > get_score(other);
}

bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves != 9) return false;
    char other = player.get_symbol() == 'S' ? 'U' : 'S';
    return get_score(player.get_symbol()) < get_score(other);
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves != 9) return false;
    char other = player.get_symbol() == 'S' ? 'U' : 'S';
    return get_score(player.get_symbol()) == get_score(other);
}

std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const {
    return std::make_unique<SUSBoard>(*this);
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (symbol != 'S' && symbol != 'U') return moves;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == BLANK) moves.emplace_back(r, c, symbol);
        }
    }
    return moves;
}

int SUSBoard::get_score(char symbol) const {
    if (symbol == 'S') return scoreS;
    if (symbol == 'U') return scoreU;
    return 0;
}