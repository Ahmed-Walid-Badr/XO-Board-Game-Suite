#include "Games.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <random>
#include <utility>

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

SUSAIPlayer::SUSAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

std::optional<bgf::Move<char>> SUSAIPlayer::choose_move() {
    const bgf::Board<char>* base = get_board_ptr();
    if (!base) return std::nullopt;
    auto copy = base->clone();
    auto* board = dynamic_cast<SUSBoard*>(copy.get());
    if (!board) return std::nullopt;
    auto moves = board->get_valid_moves(symbol);
    if (moves.empty()) return std::nullopt;
    int bestValue = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> bestMove;
    for (const auto& move : moves) {
        auto testBase = board->clone();
        auto* test = dynamic_cast<SUSBoard*>(testBase.get());
        test->update_board(move);
        int value = test->get_score(symbol) - test->get_score(symbol == 'S' ? 'U' : 'S');
        if (move.get_x() == 1 && move.get_y() == 1) ++value;
        if (value > bestValue) {
            bestValue = value;
            bestMove = move;
        }
    }
    return bestMove;
}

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
    if (n_moves % 2 == 0) add_random_obstacles();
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
    return std::make_unique<ObstaclesBoard>(*this);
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

int ObstaclesBoard::evaluate(char symbol) const {
    char opponent = symbol == 'X' ? 'O' : 'X';
    const int directions[4][2] = {{0,1},{1,0},{1,1},{1,-1}};
    int score = 0;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            for (const auto& direction : directions) {
                int endR = r + 3 * direction[0];
                int endC = c + 3 * direction[1];
                if (endR < 0 || endR >= rows || endC < 0 || endC >= columns) continue;
                int mine = 0;
                int theirs = 0;
                int empty = 0;
                bool blocked = false;
                for (int k = 0; k < 4; ++k) {
                    char value = board[r + k * direction[0]][c + k * direction[1]];
                    if (value == symbol) ++mine;
                    else if (value == opponent) ++theirs;
                    else if (value == BLANK) ++empty;
                    else blocked = true;
                }
                if (!blocked) {
                    if (mine == 3 && empty == 1) score += 80;
                    else if (mine == 2 && empty == 2) score += 12;
                    if (theirs == 3 && empty == 1) score -= 100;
                    else if (theirs == 2 && empty == 2) score -= 15;
                }
            }
        }
    }
    return score;
}

ObstaclesAIPlayer::ObstaclesAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

std::optional<bgf::Move<char>> ObstaclesAIPlayer::choose_move() {
    const bgf::Board<char>* base = get_board_ptr();
    if (!base) return std::nullopt;
    auto original = base->clone();
    auto* board = dynamic_cast<ObstaclesBoard*>(original.get());
    if (!board) return std::nullopt;
    auto moves = board->get_valid_moves(symbol);
    if (moves.empty()) return std::nullopt;
    char opponent = symbol == 'X' ? 'O' : 'X';
    bgf::Player<char> selfProbe("AI", symbol, bgf::PlayerType::AI);
    bgf::Player<char> opponentProbe("Opponent", opponent, bgf::PlayerType::HUMAN);
    int bestScore = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> bestMove;
    for (const auto& move : moves) {
        auto testBase = board->clone();
        auto* test = dynamic_cast<ObstaclesBoard*>(testBase.get());
        test->update_board(move);
        int score = test->evaluate(symbol);
        if (test->is_win(selfProbe)) score += 100000;
        auto replies = test->get_valid_moves(opponent);
        for (const auto& reply : replies) {
            auto replyBase = test->clone();
            auto* replyBoard = dynamic_cast<ObstaclesBoard*>(replyBase.get());
            replyBoard->update_board(reply);
            if (replyBoard->is_win(opponentProbe)) score -= 50000;
        }
        if (move.get_x() >= 2 && move.get_x() <= 3 && move.get_y() >= 2 && move.get_y() <= 3)
            score += 2;
        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
        }
    }
    return bestMove;
}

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

MemoryAIPlayer::MemoryAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

std::optional<bgf::Move<char>> MemoryAIPlayer::choose_move() {
    const bgf::Board<char>* base = get_board_ptr();
    if (!base) return std::nullopt;
    auto original = base->clone();
    auto* board = dynamic_cast<MemoryBoard*>(original.get());
    if (!board) return std::nullopt;
    auto moves = board->get_valid_moves(symbol);
    if (moves.empty()) return std::nullopt;
    char opponent = symbol == 'X' ? 'O' : 'X';

    static std::mt19937 generator(std::random_device{}());
    std::bernoulli_distribution remembers(0.85);
    char known[3][3];
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            known[r][c] = board->real[r][c];
            if (known[r][c] != ' ' && !remembers(generator)) known[r][c] = '?';
        }
    }

    auto completes = [&](char who, int r, int c) {
        for (const auto& line : kMemoryLines) {
            bool includesMove = false;
            bool all = true;
            for (int k = 0; k < 3; ++k) {
                int lr = line[k][0];
                int lc = line[k][1];
                if (lr == r && lc == c) includesMove = true;
                else if (known[lr][lc] != who) all = false;
            }
            if (includesMove && all) return true;
        }
        return false;
    };

    for (const auto& move : moves)
        if (completes(symbol, move.get_x(), move.get_y())) return move;
    for (const auto& move : moves)
        if (completes(opponent, move.get_x(), move.get_y())) return move;

    std::shuffle(moves.begin(), moves.end(), generator);
    int bestScore = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> bestMove;
    for (const auto& move : moves) {
        int r = move.get_x();
        int c = move.get_y();
        int score = 0;
        if (r == 1 && c == 1) score += 3;
        else if ((r == 0 || r == 2) && (c == 0 || c == 2)) score += 2;
        for (const auto& line : kMemoryLines) {
            bool includesMove = false;
            int mine = 0;
            int theirs = 0;
            for (int k = 0; k < 3; ++k) {
                int lr = line[k][0];
                int lc = line[k][1];
                if (lr == r && lc == c) includesMove = true;
                else if (known[lr][lc] == symbol) ++mine;
                else if (known[lr][lc] == opponent) ++theirs;
            }
            if (includesMove && theirs == 0) score += 1 + mine;
        }
        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
        }
    }
    return bestMove;
}

SUSConsoleUI::SUSConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
    auto create = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        if (type == bgf::PlayerType::RANDOM)
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        if (type == bgf::PlayerType::AI)
            return std::make_shared<SUSAIPlayer>(name, symbol);
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };
    return {create("Player S", 'S'), create("Player U", 'U')};
}

std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    std::cout << player.get_name() << " (" << player.get_symbol() << "), enter row and column (0-2): ";
    while (!(std::cin >> r >> c) || r < 0 || r > 2 || c < 0 || c > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Enter two values from 0 to 2: ";
    }
    return bgf::Move<char>(r, c, player.get_symbol());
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

ObstaclesConsoleUI::ObstaclesConsoleUI() : bgf::ConsoleUI<char>(2) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> ObstaclesConsoleUI::setup_players() {
    auto create = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        if (type == bgf::PlayerType::RANDOM)
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        if (type == bgf::PlayerType::AI)
            return std::make_shared<ObstaclesAIPlayer>(name, symbol);
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };
    return {create("Player X", 'X'), create("Player O", 'O')};
}

std::optional<bgf::Move<char>> ObstaclesConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    std::cout << player.get_name() << " (" << player.get_symbol() << "), enter row and column (0-5): ";
    while (!(std::cin >> r >> c) || r < 0 || r > 5 || c < 0 || c > 5) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Enter two values from 0 to 5: ";
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}

MemoryConsoleUI::MemoryConsoleUI() : bgf::ConsoleUI<char>(2) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MemoryConsoleUI::setup_players() {
    auto create = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        if (type == bgf::PlayerType::RANDOM)
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        if (type == bgf::PlayerType::AI)
            return std::make_shared<MemoryAIPlayer>(name, symbol);
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };
    return {create("Player X", 'X'), create("Player O", 'O')};
}

std::optional<bgf::Move<char>> MemoryConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    std::cout << player.get_name() << " (" << player.get_symbol() << "), enter row and column (0-2): ";
    while (!(std::cin >> r >> c) || r < 0 || r > 2 || c < 0 || c > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Enter two values from 0 to 2: ";
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}
