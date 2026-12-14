#include "Obstacle_XO.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <random>
#include <utility>

ObstaclesBoard::ObstaclesBoard() : bgf::Board<char>(6, 6, BLANK) {}

void ObstaclesBoard::add_random_obstacles() {
    std::vector<std::pair<int, int>> emptyCells;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == BLANK) emptyCells.emplace_back(r, c);
        }
    }
    std::random_device rd;
    std::mt19937 generator(rd());
    std::shuffle(emptyCells.begin(), emptyCells.end(), generator);
    int count = std::min(2, static_cast<int>(emptyCells.size()));
    for (int i = 0; i < count; ++i) {
        auto cell = emptyCells[i];
        board[cell.first][cell.second] = '#';
        last_change.push_back(cell);
    }
}

bool ObstaclesBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char symbol = move.get_symbol();
    if (!in_bounds(r, c) || board[r][c] != BLANK) return false;
    if (symbol != 'X' && symbol != 'O') return false;
    last_change.clear();
    board[r][c] = symbol;
    last_change.emplace_back(r, c);
    ++n_moves;
    if (n_moves % 2 == 0 && !is_simulating) add_random_obstacles();
    obstacle_history.push_back(last_change);
    return true;
}

bool ObstaclesBoard::undo_move(const bgf::Move<char>&) {
    if (obstacle_history.empty()) return false;
    const auto& changes = obstacle_history.back();
    for (const auto& cell : changes) board[cell.first][cell.second] = BLANK;
    obstacle_history.pop_back();
    --n_moves;
    last_change.clear();
    return true;
}

bool ObstaclesBoard::has_four(char symbol) const {
    const int directions[4][2] = {{0,1},{1,0},{1,1},{1,-1}};
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] != symbol) continue;
            for (const auto& direction : directions) {
                int endR = r + 3 * direction[0];
                int endC = c + 3 * direction[1];
                if (endR < 0 || endR >= rows || endC < 0 || endC >= columns) continue;
                bool match = true;
                for (int k = 1; k < 4; ++k) {
                    if (board[r + k * direction[0]][c + k * direction[1]] != symbol) {
                        match = false;
                        break;
                    }
                }
                if (match) return true;
            }
        }
    }
    return false;
}

bool ObstaclesBoard::is_win(const bgf::Player<char>& player) const {
    return has_four(player.get_symbol());
}

bool ObstaclesBoard::is_draw(const bgf::Player<char>&) const {
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == BLANK) return false;
        }
    }
    return true;
}

std::unique_ptr<bgf::Board<char>> ObstaclesBoard::clone() const {
    std::unique_ptr<ObstaclesBoard> copy = std::make_unique<ObstaclesBoard>(*this);
    copy -> is_simulating = true;
    return copy;
}

std::vector<bgf::Move<char>> ObstaclesBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == BLANK) moves.emplace_back(r, c, symbol);
        }
    }
    return moves;
}
