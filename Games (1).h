#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class SUSBoard : public bgf::Board<char> {
    static constexpr char BLANK = ' ';
    int scoreS = 0;
    int scoreU = 0;
    int count_sus_through(int r, int c) const;
public:
    SUSBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    int get_score(char symbol) const;
};

class SUSAIPlayer : public bgf::Player<char> {
public:
    SUSAIPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class FourBoard : public bgf::Board<char> {
    static constexpr char BLANK = ' ';
    bool has_four(char symbol) const;
    int evaluate_window(char a, char b, char c, char d, char me) const;
    int evaluate(char me) const;
    int minimax(int depth, int alpha, int beta, bool maximizing, char me);
    friend class FourAIPlayer;
public:
    FourBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class FourAIPlayer : public bgf::Player<char> {
public:
    FourAIPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class ObstaclesBoard : public bgf::Board<char> {
    friend class ObstaclesAIPlayer;
    static constexpr char BLANK = ' ';
    std::vector<std::vector<std::pair<int, int>>> obstacle_history;
    std::vector<std::pair<int, int>> last_change;
    bool has_four(char symbol) const;
    int evaluate(char symbol) const;
    void add_random_obstacles();
public:
    ObstaclesBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class ObstaclesAIPlayer : public bgf::Player<char> {
public:
    ObstaclesAIPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class MemoryBoard : public bgf::Board<char> {
    friend class MemoryAIPlayer;
    static constexpr char BLANK = ' ';
    static constexpr char HIDDEN = '?';
    std::array<std::array<char, 3>, 3> real{};
    bool has_three(char symbol) const;
    void refresh_display();
public:
    MemoryBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class MemoryAIPlayer : public bgf::Player<char> {
public:
    MemoryAIPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class SUSConsoleUI : public bgf::ConsoleUI<char> {
public:
    SUSConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

class FourConsoleUI : public bgf::ConsoleUI<char> {
public:
    FourConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

class ObstaclesConsoleUI : public bgf::ConsoleUI<char> {
public:
    ObstaclesConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

class MemoryConsoleUI : public bgf::ConsoleUI<char> {
public:
    MemoryConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
