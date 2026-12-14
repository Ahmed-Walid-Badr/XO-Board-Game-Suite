#ifndef XO_BOARD_GAME_SUITE_DIAMONDXO_H
#define XO_BOARD_GAME_SUITE_DIAMONDXO_H
#include "BoardGame_Framework.h"

class DiamondBoard : public bgf:: Board <char>
{
private:
    static constexpr char BLANK = ' ';
    static constexpr char INVALID = '#';
    static constexpr int PLAYABLE_CELLS = 25 ;

    bool is_valid_cell ( int Row , int Colm ) const ;
    bool check_winning_cond_ ( char symbol ) const ;

public:
    DiamondBoard () ;

    bool update_board ( const bgf::Move<char>& move) override ;
    bool is_win ( const bgf:: Player <char> & player ) const override ;
    bool is_draw ( const bgf:: Player <char> & player ) const override ;

    std:: vector < bgf ::Move < char >> get_valid_moves ( char symbol ) const override ;
};

class DiamondUI : public bgf:: ConsoleUI <char>
{
private:
    bgf:: PlayerType promot_type ( const std:: string & label ) ;

public:
    DiamondUI () ;

    std::array <std:: shared_ptr < bgf:: Player <char> > , 2 > setup_players () override ;
    std::optional <bgf:: Move <char> > get_human_move ( const bgf:: Player <char> & player ) override ;
};

#endif //XO_BOARD_GAME_SUITE_DIAMONDXO_H
