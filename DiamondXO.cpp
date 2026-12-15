#include "DiamondXO.h"
#include <cstdlib>
#include "BoardGame_Framework.h"
#include <algorithm>
#include <iostream>
#include <limits>

DiamondBoard::DiamondBoard() : bgf::Board <char> ( 7 , 7 , BLANK )
{
    for ( int i = 0 ; i < 7 ; i++ )
    {
        for ( int j = 0 ; j < 7 ; j++ )
        {
            if ( std:: abs ( i - 3 ) + std::abs ( j - 3 ) > 3 )
                board [i][j] = INVALID ;
        }
    }
}

bool DiamondBoard::is_valid_cell(int Row , int Colm ) const
{
    return in_bounds ( Row , Colm ) && board [Row][Colm] != INVALID ;
}

bool DiamondBoard::update_board(const bgf::Move<char>& move)
{
    int x = move.get_x () ;
    int y = move.get_y () ;

    if ( ! is_valid_cell ( x , y ) or board [x][y] != BLANK )
    {
        return false ;
    }

    board [x][y] = move.get_symbol () ;
    ++n_moves ;
    return true ;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (! is_valid_cell ( x , y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}


std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return std::make_unique<DiamondBoard>(*this);
}


// //



bool DiamondBoard::check_winning_cond_(char symbol) const
{
    static const int dx [4] = { 0 , 1 , 1 , 1 } ;
    static const int dy [4] = { 1 , 0 , 1 , -1 } ;

    bool has3 [4] = { false , false , false , false };
    bool has4 [4] = { false , false , false , false };

    for ( int i = 0 ; i < rows ; i++ )
    {
        for ( int j = 0 ; j < columns ; j++ )
        {
            for ( int d = 0 ; d < 4 ; d++ )
            {
                int len = 0 ;
                int x = i , y = j ;
                while ( len < 4 && in_bounds ( x , y ) && board [x][y] == symbol )
                {
                    len++ ;
                    x += dx [d] ;
                    y += dy [d] ;
                }
                if ( len >= 3 ) has3 [d] = true ;
                if ( len >= 4 ) has4 [d] = true ;
            }
            for ( int a = 0 ; a < 4 ; a++ )
            {
                for ( int b = 0 ; b < 4 ; b++ )
                {
                    if ( a != b && has3 [b] && has4 [a] )
                        return true ;
                }
            }
        }
    }
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const
{
    return  check_winning_cond_ ( player.get_symbol () );
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const
{
    return n_moves == PLAYABLE_CELLS && !check_winning_cond_ ( player.get_symbol () )
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves ;
    for ( int i = 0 ; i < rows ; i++ )
        for ( int j = 0 ; j < columns ; j++ )
        if ( board [i][j] == BLANK )
            moves.emplace_back ( i , j , symbol ) ;
    return moves ;
}

std::vector<bgf::Move<char>> DiamondBoard::get_display_matrix () const ;
{
    auto m = board ;

    for ( auto & row : m )
        for ( auto & c : row )
            if ( c == INVALID )
                c = ' ' ;

    return m ; 
}

DiamondUI::DiamondUI ()
    : bgf::ConsoleUI <char> (3) {
}

bgf:: PlayerType DiamondUI :: promot_type ( const std:: string & label )
{
    std::cout << "Choose " << label << " type : " << std::endl
    << "1. Human" << std::endl
    << "2. Random Computer" << std::endl ;

    int choice = 1 ;

    while ( ! ( std::cin >> choice ) or choice < 1 or choice > 2 )
    {
        std::cin.clear () ;
        std::cin.ignore ( std:: numeric_limits < std:: streamsize> :: max () , '\n' ) ;
        std::cout << "Invalid input. Please enter 1 or 2 : ";
    }
    return ( choice == 2 ) ? bgf::PlayerType::RANDOM : bgf:: PlayerType::HUMAN ;
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondUI::setup_players() {
    auto create_player = [ this ] ( const std::string & label , char symbol ) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name ( label ) ;
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}



std::optional<bgf::Move<char>> DiamondUI::get_human_move(const bgf::Player<char>& player)
{
    int x, y ;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 6): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 6 || y < 0 || y > 6 )
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 6 : ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}