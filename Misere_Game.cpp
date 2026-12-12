#include "Misere_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

MisereBoard::MisereBoard() : bgf::Board<char>(3, 3, ' ') {}

bool MisereBoard::has_three_in_a_row(char symbol) const {
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol)
            return true;
        if (board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol)
            return true;
    }
    if (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol)
        return true;
    if (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol)
        return true;

    return false;
}

bool MisereBoard::is_full() const {
    return n_moves >= 9;
}

bool MisereBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (x < 0 || x >= 3 || y < 0 || y >= 3 || board[x][y] != ' ') {
        return false;
    }
    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}

bool MisereBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (x < 0 || x >= 3 || y < 0 || y >= 3 || board[x][y] == ' ') {
        return false;
    }
    board[x][y] = ' ';
    --n_moves;
    return true;
}

bool MisereBoard::is_win(const bgf::Player<char>& player) const {
    (void)player;
    return false;
}

bool MisereBoard::is_lose(const bgf::Player<char>& player) const {
    return has_three_in_a_row(player.get_symbol());
}

bool MisereBoard::is_draw(const bgf::Player<char>& player) const {
    (void)player;
    return is_full() && !has_three_in_a_row('X') && !has_three_in_a_row('O');
}

std::unique_ptr<bgf::Board<char>> MisereBoard::clone() const {
    return std::make_unique<MisereBoard>(*this);
}

std::vector<bgf::Move<char>> MisereBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[i][j] == ' ') {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

MisereAIPlayer::MisereAIPlayer(const std::string& name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

char MisereAIPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

int MisereAIPlayer::minimax(MisereBoard& b, int depth, bool is_maximizing) {
    char ai_sym = symbol;
    char opp_sym = opponent_symbol();

    if (b.has_three_in_a_row(ai_sym)) {
        return -10 + depth;
    }
    if (b.has_three_in_a_row(opp_sym)) {
        return 10 - depth;
    }
    if (b.is_full()) {
        return 0;
    }

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& mv : b.get_valid_moves(ai_sym)) {
            b.update_board(mv);
            int score = minimax(b, depth + 1, false);
            b.undo_move(mv);
            best_score = std::max(best_score, score);
        }
        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& mv : b.get_valid_moves(opp_sym)) {
            b.update_board(mv);
            int score = minimax(b, depth + 1, true);
            b.undo_move(mv);
            best_score = std::min(best_score, score);
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> MisereAIPlayer::choose_move() {
    const bgf::Board<char>* base_ptr = this->get_board_ptr();
    if (!base_ptr) return std::nullopt;

    auto cloned = base_ptr->clone();
    auto* sim_board = dynamic_cast<MisereBoard*>(cloned.get());
    if (!sim_board) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& mv : sim_board->get_valid_moves(symbol)) {
        sim_board->update_board(mv);
        int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(mv);

        if (score > best_score) {
            best_score = score;
            best_move = mv;
        }
    }
    return best_move;
}

MisereConsoleUI::MisereConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MisereConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        if (type == bgf::PlayerType::AI) {
            return std::make_shared<MisereAIPlayer>(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> MisereConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter row and col (0 to 2): ";
    if (!(std::cin >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}