#include "Four_XO.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <random>
#include <utility>

FourBoard::FourBoard() : bgf::Board<char>(6, 7, BLANK) {}

bool FourBoard::update_board(const bgf::Move<char>& move) {
    int column = move.get_y();
    char symbol = move.get_symbol();
    if (column < 0 || column >= columns) return false;
    if (symbol != 'X' && symbol != 'O') return false;
    for (int r = rows - 1; r >= 0; --r) {
        if (board[r][column] == BLANK) {
            board[r][column] = symbol;
            ++n_moves;
            return true;
        }
    }
    return false;
}

bool FourBoard::undo_move(const bgf::Move<char>& move) {
    int column = move.get_y();
    if (column < 0 || column >= columns) return false;
    for (int r = 0; r < rows; ++r) {
        if (board[r][column] != BLANK) {
            board[r][column] = BLANK;
            --n_moves;
            return true;
        }
    }
    return false;
}

bool FourBoard::has_four(char symbol) const {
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

bool FourBoard::is_win(const bgf::Player<char>& player) const {
    return has_four(player.get_symbol());
}

bool FourBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves == rows * columns;
}

std::unique_ptr<bgf::Board<char>> FourBoard::clone() const {
    return std::make_unique<FourBoard>(*this);
}

std::vector<bgf::Move<char>> FourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int c = 0; c < columns; ++c) {
        if (board[0][c] == BLANK) moves.emplace_back(0, c, symbol);
    }
    return moves;
}

int FourBoard::evaluate_window(char a, char b, char c, char d, char me) const {
    char opponent = me == 'X' ? 'O' : 'X';
    char values[4] = {a, b, c, d};
    int mine = 0;
    int theirs = 0;
    int empty = 0;
    for (char value : values) {
        if (value == me) ++mine;
        else if (value == opponent) ++theirs;
        else if (value == BLANK) ++empty;
    }
    if (mine == 4) return 100000;
    if (theirs == 4) return -100000;
    if (mine == 3 && empty == 1) return 100;
    if (mine == 2 && empty == 2) return 12;
    if (theirs == 3 && empty == 1) return -120;
    if (theirs == 2 && empty == 2) return -15;
    return 0;
}

int FourBoard::evaluate(char me) const {
    int score = 0;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c + 3 < columns; ++c)
            score += evaluate_window(board[r][c], board[r][c+1], board[r][c+2], board[r][c+3], me);
    }
    for (int c = 0; c < columns; ++c) {
        for (int r = 0; r + 3 < rows; ++r)
            score += evaluate_window(board[r][c], board[r+1][c], board[r+2][c], board[r+3][c], me);
    }
    for (int r = 0; r + 3 < rows; ++r) {
        for (int c = 0; c + 3 < columns; ++c)
            score += evaluate_window(board[r][c], board[r+1][c+1], board[r+2][c+2], board[r+3][c+3], me);
    }
    for (int r = 0; r + 3 < rows; ++r) {
        for (int c = 3; c < columns; ++c)
            score += evaluate_window(board[r][c], board[r+1][c-1], board[r+2][c-2], board[r+3][c-3], me);
    }
    for (int r = 0; r < rows; ++r) {
        if (board[r][3] == me) score += 5;
    }
    return score;
}

int FourBoard::minimax(int depth, int alpha, int beta, bool maximizing, char me) {
    char opponent = me == 'X' ? 'O' : 'X';
    if (has_four(me)) return 100000 + depth;
    if (has_four(opponent)) return -100000 - depth;
    auto moves = get_valid_moves(maximizing ? me : opponent);
    if (depth == 0 || moves.empty()) return evaluate(me);
    if (maximizing) {
        int best = std::numeric_limits<int>::min();
        for (const auto& move : moves) {
            update_board(move);
            best = std::max(best, minimax(depth - 1, alpha, beta, false, me));
            undo_move(move);
            alpha = std::max(alpha, best);
            if (beta <= alpha) break;
        }
        return best;
    }
    int best = std::numeric_limits<int>::max();
    for (const auto& move : moves) {
        update_board(move);
        best = std::min(best, minimax(depth - 1, alpha, beta, true, me));
        undo_move(move);
        beta = std::min(beta, best);
        if (beta <= alpha) break;
    }
    return best;
}

FourAIPlayer::FourAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

std::optional<bgf::Move<char>> FourAIPlayer::choose_move() {
    const bgf::Board<char>* base = get_board_ptr();
    if (!base) return std::nullopt;
    auto original = base->clone();
    auto* board = dynamic_cast<FourBoard*>(original.get());
    if (!board) return std::nullopt;
    auto moves = board->get_valid_moves(symbol);
    if (moves.empty()) return std::nullopt;
    int bestScore = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> bestMove;
    for (const auto& move : moves) {
        auto testBase = board->clone();
        auto* test = dynamic_cast<FourBoard*>(testBase.get());
        test->update_board(move);
        int score = test->minimax(4, std::numeric_limits<int>::min() + 1,
                                  std::numeric_limits<int>::max(), false, symbol);
        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
        }
    }
    return bestMove;
}

FourConsoleUI::FourConsoleUI() : bgf::ConsoleUI<char>(2) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourConsoleUI::setup_players() {
    auto create = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        if (type == bgf::PlayerType::RANDOM)
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        if (type == bgf::PlayerType::AI)
            return std::make_shared<FourAIPlayer>(name, symbol);
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };
    return {create("Player X", 'X'), create("Player O", 'O')};
}

std::optional<bgf::Move<char>> FourConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int column;
    std::cout << player.get_name() << " (" << player.get_symbol() << "), choose column (0-6): ";
    while (!(std::cin >> column) || column < 0 || column > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Enter a column from 0 to 6: ";
    }
    return bgf::Move<char>(0, column, player.get_symbol());
}
