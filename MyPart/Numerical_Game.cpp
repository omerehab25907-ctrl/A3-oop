#include "Numerical_Game.h"
#include <iostream>
#include <limits>
#include <string>
using namespace std;

bool LineIs15(int a,int b, int c) {
    if (a==0 || b==0 || c==0) {
        return false;
    }
    return a + b + c == 15;

}
NumericalBoard::NumericalBoard() : bgf::Board<int>(3 ,3 ,0 ) {

    for (int i = 0; i < 10; i++) {
        used[i] = false;

    }
    last_num = 0;
}
bool NumericalBoard::update_board(const bgf::Move<int> & move) {
    int x = move.get_x();
    int y = move.get_y();
    int num = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != 0 ) {
        return false;
    }

    if (num < 1 || num > 9 || used[num]) {
        return false;
    }
    board[x][y] = num;
    used[num] = true;
    last_num = num;
    n_moves++;
    return true;

}
bool NumericalBoard::is_win(const bgf::Player<int> &player) const {
   bool found = false;
    for (int i = 0; i < 3; i++) {
      if (LineIs15(board[i][0], board[i][1], board[i][2])) found = true;
      if (LineIs15(board[0][i], board[1][i], board[2][i])) found = true;

    }
  if (LineIs15(board[0][0], board[1][1], board[2][2])) found = true;
  if (LineIs15(board[0][2], board[1][1], board[2][0])) found = true;

    if (found == false) {
        return false;
    }

    return last_num % 2 == player.get_symbol() % 2;


}


bool NumericalBoard::is_draw(const bgf::Player<int> &player) const {
    return n_moves == 9 && !is_win(player);
}

vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
    vector<bgf::Move<int>> moves;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] != 0) continue;
            for (int num = 1; num <= 9; num++) {
                if (used[num] == false && num % 2 == symbol % 2) {
                    moves.push_back(bgf::Move<int>(i , j, num));
                }
            }




        }
    }
    return moves;
}

NumericalConsoleUI::NumericalConsoleUI() : bgf::ConsoleUI<int>(3) {

}

array<shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    array<shared_ptr<bgf::Player<int>>, 2> players;

    string name1 = prompt_player_name("Player 1");
    bgf::PlayerType type1 = prompt_player_type("Player 1");

    if (type1 == bgf::PlayerType::HUMAN) {
        players[0] = make_shared<bgf::Player<int>>(name1, 1, type1);
    } else {
        players[0] = make_shared<bgf::RandomPlayer<int>>(name1, 1);
    }
 string name2 = prompt_player_name("Player 2");
    bgf::PlayerType type2 = prompt_player_type("Player 2");
    if (type2 == bgf::PlayerType::HUMAN) {
        players[1] = make_shared<bgf::Player<int>>(name2, 2, type2);

    } else {
        players[1] = make_shared<bgf::RandomPlayer<int>>(name2, 2);
    }

return players;

}

optional<bgf::Move<int> > NumericalConsoleUI::get_human_move(const bgf::Player<int> &player) {
  int x, y, num;
  cout<< player.get_name() << ", enter row, column number: ";
    cin >> x >> y >> num;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        return nullopt;
    }

    if (num % 2 != player.get_symbol() % 2) {
        cout<< "wrong number type!\n";
        return nullopt;
    }

    return bgf::Move<int>(x, y, num);




}
