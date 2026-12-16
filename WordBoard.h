#ifndef WORD_BOARD_H
#define WORD_BOARD_H

#include "BoardGame_Framework.h"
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
    bool update_board(const bgf::Move<char>& move) ;
    bool is_win(bgf::Player<char>* player) ;
    bool is_draw(bgf::Player<char>* player) ;
    std::vector<std::vector<char>> get_display_matrix() const ;
};

#endif