#ifndef XO_BOARD_GAME_SUITE_NUMERICALXO_H
#define XO_BOARD_GAME_SUITE_NUMERICALXO_H
#include "BoardGame_Framework.h"

class NumericalBoard : public bgf:: Board <char>
{
private:
    bool number_used ( char digit ) const ;
    bool check_winning_cond_ () const ;

public:
    static constexpr char BLANK = ' ';

    NumericalBoard () ;

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std:: vector <bgf:: Move <char>> get_valid_moves(char symbol) const override;
};

class NumericalUI : public bgf:: ConsoleUI <char>
{
    bgf::PlayerType prompt_type ( const std::string & label ) ;

public:
    NumericalUI () ;

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};



#endif //XO_BOARD_GAME_SUITE_NUMERICALXO_H
