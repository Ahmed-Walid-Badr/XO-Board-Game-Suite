#ifndef WORD_BOARD_H
#define WORD_BOARD_H

#include "BoardGame_Framework.h"
#include <string>
#include <unordered_set>
#include <vector>

class WordBoard : public bgf::Board<char> {
private:
    std::vector<std::vector<char>> grid;
    std::unordered_set<std::string> dict;
    int moves;

    void load_dict(const std::string& path);
    bool has_valid_word() const;

public:
    WordBoard(const std::string& dict_path = "dic.txt");
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<std::vector<char>> get_display_matrix() const override;
};

#endif