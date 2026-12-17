#ifndef WORD_BOARD_H
#define WORD_BOARD_H

#include "BoardGame_Framework.h"
#include <memory>
#include <string>
#include <unordered_set>
#include <vector>

class WordBoard : public bgf::Board<char> {
private:
    std::unordered_set<std::string> dict;

    void load_dict(const std::string& path);
    bool has_valid_word() const;

public:
    explicit WordBoard(const std::string& dict_path = "dic.txt");

    bool update_board(const bgf::Move<char>& move) ;
    bool undo_move(const bgf::Move<char>& move) ;
    bool is_win(const bgf::Player<char>& player) ;
    bool is_draw(const bgf::Player<char>& player) ;
    std::unique_ptr<bgf::Board<char>> clone() ;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) ;
};

#endif