#include "FiveByFive_Game.h"
#include <iostream>
#include <limits>

FiveByFiveBoard::FiveByFiveBoard()
    : bgf::Board<char>(5, 5, BLANK) {
}

int FiveByFiveBoard::count_three_in_a_row(char symbol) const {
    int count = 0;

    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j <= 2; ++j) {
            if (board[i][j] == symbol && board[i][j + 1] == symbol && board[i][j + 2] == symbol) {
                ++count;
            }
        }
    }

    for (int j = 0; j < 5; ++j) {
        for (int i = 0; i <= 2; ++i) {
            if (board[i][j] == symbol && board[i + 1][j] == symbol && board[i + 2][j] == symbol) {
                ++count;
            }
        }
    }

    for (int i = 0; i <= 2; ++i) {
        for (int j = 0; j <= 2; ++j) {
            if (board[i][j] == symbol && board[i + 1][j + 1] == symbol && board[i + 2][j + 2] == symbol) {
                ++count;
            }
        }
    }

    for (int i = 0; i <= 2; ++i) {
        for (int j = 2; j < 5; ++j) {
            if (board[i][j] == symbol && board[i + 1][j - 1] == symbol && board[i + 2][j - 2] == symbol) {
                ++count;
            }
        }
    }

    return count;
}

int FiveByFiveBoard::count_three_in_a_row(const bgf::Player<char>& player) const {
    return count_three_in_a_row(player.get_symbol());
}

bool FiveByFiveBoard::is_finished() const {
    return n_moves >= MAX_MOVES;
}

bool FiveByFiveBoard::is_finished(int moves_count) const {
    return moves_count >= MAX_MOVES;
}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (is_finished() || !in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool FiveByFiveBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    if (!is_finished()) {
        return false;
    }

    char my_sym = player.get_symbol();
    char opp_sym = (my_sym == 'X') ? 'O' : 'X';

    int my_score = count_three_in_a_row(my_sym);
    int opp_score = count_three_in_a_row(opp_sym);

    return my_score > opp_score;
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {
    if (!is_finished()) {
        return false;
    }

    char my_sym = player.get_symbol();
    char opp_sym = (my_sym == 'X') ? 'O' : 'X';

    return count_three_in_a_row(my_sym) == count_three_in_a_row(opp_sym);
}

std::unique_ptr<bgf::Board<char>> FiveByFiveBoard::clone() const {
    return std::make_unique<FiveByFiveBoard>(*this);
}

std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (is_finished()) {
        return moves;
    }

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== FiveByFiveRandomPlayer ====================

FiveByFiveRandomPlayer::FiveByFiveRandomPlayer(std::string name, char symbol)
    : bgf::RandomPlayer<char>(std::move(name), symbol) {
}

std::optional<bgf::Move<char>> FiveByFiveRandomPlayer::choose_move() {
    return bgf::RandomPlayer<char>::choose_move();
}

// ==================== FiveByFiveConsoleUI ====================

FiveByFiveConsoleUI::FiveByFiveConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FiveByFiveConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<FiveByFiveRandomPlayer>(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}

void FiveByFiveConsoleUI::display_message(const std::string& message) {
    bgf::ConsoleUI<char>::display_message(message);
}

void FiveByFiveConsoleUI::display_message(const std::string& title, int score) const {
    std::cout << title << ": " << score << "\n";
}