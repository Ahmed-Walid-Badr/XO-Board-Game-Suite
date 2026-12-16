#include "FourByFour_XO.h"
#include "MinMaxPlayer.h"

//=================== FourByFourBoard ===================

FourByFourBoard::FourByFourBoard():Board(4, 4, ' ')
{
    board[0][0] = board[0][2] = board[3][1] = board[3][3] = 'O';
    board[0][1] = board[0][3] = board[3][0] = board[3][2] = 'X';
}

bool FourByFourBoard::update_board(const Move<char>& move)
{
    int new_x = move.get_x();
    int new_y = move.get_y();
    int old_x = move.get_from_x().value_or(0);
    int old_y = move.get_from_y().value_or(0);
    char symbol = move.get_symbol();

    int squares_moved_on_x = abs(new_x - old_x);
    int squares_moved_on_y = abs(new_y - old_y);

    if (!in_bounds(new_x, new_y) || board[new_x][new_y] != ' ' || board[old_x][old_y] != symbol || squares_moved_on_x + squares_moved_on_y != 1 ) return false;

    board[old_x][old_y] = ' ';
    board[new_x][new_y] = symbol;
    n_moves++;

    return true;
}

bool FourByFourBoard::undo_move(const Move<char>& move)
{
    int new_x = move.get_x();
    int new_y = move.get_y();
    int old_x = move.get_from_x().value_or(0);
    int old_y = move.get_from_y().value_or(0);
    char symbol = move.get_symbol();

    if (n_moves < 1) return false;
    board[old_x][old_y] = symbol;
    board[new_x][new_y] = ' ';
    n_moves--;

    return true;
}

bool FourByFourBoard::is_win(const Player<char>& player) const
{
    char symbol = player.get_symbol();

    for(int i = 0; i < 4; i++)
    {
        if ((board[i][0] == symbol || board[i][3] == symbol) && board[i][1] == symbol && board[i][2] == symbol) return true;
        if ((board[0][i] == symbol || board[3][i] == symbol) && board[1][i] == symbol && board[2][i] == symbol) return true;
    }

    return ((board[0][0] == symbol || board[3][3] == symbol) && board[1][1] == symbol && board[2][2] == symbol) || ((board[0][3] == symbol || board[3][0] == symbol) && board[1][2] == symbol && board[2][1] == symbol
            || board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol) || (board[1][3] == symbol && board[2][2] == symbol && board[3][1] == symbol) || (board[1][0] == symbol && board[2][1] == symbol && board[3][2] == symbol
            || board[0][1] == symbol && board[1][2] == symbol && board[2][3] == symbol);
}

bool FourByFourBoard::is_draw(const Player<char>& player) const
{
    return false;
}

unique_ptr<Board<char>> FourByFourBoard::clone() const
{
    return make_unique<FourByFourBoard> (*this);
}

vector<Move<char>> FourByFourBoard::get_valid_moves(char symbol) const
{
    vector<Move<char>> valid_moves;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j<columns; j++)
        {
            if (board[i][j] == symbol)
            {
                if (in_bounds(i - 1, j) && board[i - 1][j] == ' ') valid_moves.emplace_back(i - 1, j, symbol, i, j);
                if (in_bounds(i + 1, j) && board[i + 1][j] == ' ') valid_moves.emplace_back(i + 1, j, symbol, i, j);
                if (in_bounds(i, j - 1) && board[i][j - 1] == ' ') valid_moves.emplace_back(i, j - 1, symbol, i, j);
                if (in_bounds(i, j + 1) && board[i][j + 1] == ' ') valid_moves.emplace_back(i, j + 1, symbol, i, j);
            }
        }
    }
    return valid_moves;
}


//=================== FourByFourConsoleUI ===================

array<shared_ptr<Player<char>>, 2> FourByFourConsoleUI::setup_players()
{
    array<shared_ptr<Player<char>>, 2> players;

    auto create_player_lambda = [this](string label, char symbol) -> shared_ptr<Player<char>>
    {
        PlayerType type = prompt_player_type(label);
        string name = prompt_player_name(label);
        switch (type)
        {
            case PlayerType::HUMAN:
            {
                return make_shared<Player<char>> (name, symbol, type);
            }

            case PlayerType::RANDOM:
            {
                return make_shared<RandomPlayer<char>> (name, symbol);
            }

            case PlayerType::AI:
            {
                char opp_symbol = (symbol == 'X') ? 'O' : 'X';
                return make_shared<MinMaxPlayer<char>> (name, symbol, opp_symbol);
            }

        }
    };

    players[0] = create_player_lambda("Player X", 'X');
    players[1] = create_player_lambda("Player O", 'O');
    return players;
}

optional <Move<char>> FourByFourConsoleUI::get_human_move(const Player<char>& player)
{
    int current_x, current_y, target_x, target_y;
    cout<<'\n'<<player.get_name()<<" ("<<player.get_symbol()<<")'s turn. Enter the row (x) and column (y) of the piece to move: ";
    while (!(std::cin >> current_x >> current_y) || current_x < 0 || current_x > 3 || current_y < 0 || current_y > 3) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 3: ";
    }
    
    cout<<'\n'<<"Enter the row (x) and column (y) of the target cell: ";
    while (!(std::cin >> target_x >> target_y) || target_x < 0 || target_x > 3 || target_y < 0 || target_y > 3) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 3: ";
    }
    return Move<char>(target_x, target_y, player.get_symbol(), current_x, current_y);

}
