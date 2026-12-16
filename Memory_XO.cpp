#include "Memory_XO.h"

static const int kMemoryLines[8][3][2] = {
    {{0,0},{0,1},{0,2}}, {{1,0},{1,1},{1,2}}, {{2,0},{2,1},{2,2}},
    {{0,0},{1,0},{2,0}}, {{0,1},{1,1},{2,1}}, {{0,2},{1,2},{2,2}},
    {{0,0},{1,1},{2,2}}, {{0,2},{1,1},{2,0}}
};

MemoryBoard::MemoryBoard() : bgf::Board<char>(3, 3, BLANK) {
    for (auto& row : real) row.fill(BLANK);
}

bool MemoryBoard::has_three(char symbol) const {
    for (const auto& line : kMemoryLines) {
        if (real[line[0][0]][line[0][1]] == symbol &&
            real[line[1][0]][line[1][1]] == symbol &&
            real[line[2][0]][line[2][1]] == symbol) return true;
    }
    return false;
}

void MemoryBoard::refresh_display() {
    bool reveal = has_three('X') || has_three('O') || n_moves == 9;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (real[r][c] == BLANK) board[r][c] = BLANK;
            else board[r][c] = reveal ? real[r][c] : HIDDEN;
        }
    }
}

bool MemoryBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char symbol = move.get_symbol();
    if (!in_bounds(r, c) || real[r][c] != BLANK) return false;
    if (symbol != 'X' && symbol != 'O') return false;
    real[r][c] = symbol;
    ++n_moves;
    refresh_display();
    return true;
}

bool MemoryBoard::undo_move(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    if (!in_bounds(r, c) || real[r][c] == BLANK) return false;
    real[r][c] = BLANK;
    --n_moves;
    refresh_display();
    return true;
}

bool MemoryBoard::is_win(const bgf::Player<char>& player) const {
    return has_three(player.get_symbol());
}

bool MemoryBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves == rows * columns && !has_three('X') && !has_three('O');
}

std::unique_ptr<bgf::Board<char>> MemoryBoard::clone() const {
    return std::make_unique<MemoryBoard>(*this);
}

std::vector<bgf::Move<char>> MemoryBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (real[r][c] == BLANK) moves.emplace_back(r, c, symbol);
        }
    }
    return moves;
}