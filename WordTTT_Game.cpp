#include "WordTTT_Game.h"
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <random>

// ==================== WordTTTBoard ====================

WordTTTBoard::WordTTTBoard(const std::string& dict_file)
    : bgf::Board<char>(3, 3, BLANK) {
    load_dictionary(dict_file);
}

std::string WordTTTBoard::normalize_word(const std::string& word) const {
    std::string cleaned;
    cleaned.reserve(word.size());
    for (unsigned char ch : word) {
        if (std::isalpha(ch)) {
            cleaned.push_back(static_cast<char>(std::toupper(ch)));
        }
    }
    return cleaned;
}

void WordTTTBoard::load_dictionary(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return;
    }

    std::string token;
    while (file >> token) {
        std::string norm = normalize_word(token);
        if (norm.size() == 3) {
            dictionary.insert(norm);
        }
    }
}

bool WordTTTBoard::is_valid_word(const std::string& word) const {
    std::string norm = normalize_word(word);
    if (norm.size() != 3) {
        return false;
    }
    return dictionary.find(norm) != dictionary.end();
}

bool WordTTTBoard::is_valid_word(char c1, char c2, char c3) const {
    if (c1 == BLANK || c2 == BLANK || c3 == BLANK) {
        return false;
    }
    std::string word;
    word.push_back(c1);
    word.push_back(c2);
    word.push_back(c3);
    return is_valid_word(word);
}

bool WordTTTBoard::has_valid_word_on_board() const {
    for (int i = 0; i < 3; ++i) {
        if (is_valid_word(board[i][0], board[i][1], board[i][2]) ||
            is_valid_word(board[0][i], board[1][i], board[2][i])) {
            return true;
        }
    }

    return is_valid_word(board[0][0], board[1][1], board[2][2]) ||
        is_valid_word(board[0][2], board[1][1], board[2][0]);
}

bool WordTTTBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    unsigned char raw_sym = static_cast<unsigned char>(move.get_symbol());

    if (!in_bounds(x, y) || board[x][y] != BLANK || !std::isalpha(raw_sym)) {
        return false;
    }

    board[x][y] = static_cast<char>(std::toupper(raw_sym));
    ++n_moves;
    return true;
}

bool WordTTTBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool WordTTTBoard::is_win(const bgf::Player<char>&) const {
    return has_valid_word_on_board();
}

bool WordTTTBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> WordTTTBoard::clone() const {
    return std::make_unique<WordTTTBoard>(*this);
}

std::vector<bgf::Move<char>> WordTTTBoard::get_valid_moves(char) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(static_cast<std::size_t>(9 - n_moves) * 26);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                for (char ch = 'A'; ch <= 'Z'; ++ch) {
                    moves.emplace_back(i, j, ch);
                }
            }
        }
    }
    return moves;
}

// ==================== WordTTTRandomPlayer ====================

WordTTTRandomPlayer::WordTTTRandomPlayer(std::string name, char symbol)
    : bgf::RandomPlayer<char>(std::move(name), symbol) {
}

std::optional<bgf::Move<char>> WordTTTRandomPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) {
        return std::nullopt;
    }

    std::vector<bgf::Move<char>> moves = board->get_valid_moves(this->symbol);
    if (moves.empty()) {
        return std::nullopt;
    }

    static thread_local std::mt19937 rng{ std::random_device{}() };
    std::uniform_int_distribution<std::size_t> dist(0, moves.size() - 1);
    return moves[dist(rng)];
}

// ==================== WordTTTConsoleUI ====================

WordTTTConsoleUI::WordTTTConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordTTTConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<WordTTTRandomPlayer>(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        };

    return {
        create_player("Player 1", '1'),
        create_player("Player 2", '2')
    };
}

std::optional<bgf::Move<char>> WordTTTConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter;

    std::cout << "\n" << player.get_name() << ", enter x, y (0 to 2) and a letter (A-Z): ";

    while (!(std::cin >> x >> y >> letter) || x < 0 || x > 2 || y < 0 || y > 2 ||
        !std::isalpha(static_cast<unsigned char>(letter))) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter x (0-2), y (0-2), and a letter (A-Z): ";
    }

    return bgf::Move<char>(x, y, static_cast<char>(std::toupper(static_cast<unsigned char>(letter))));
}

void WordTTTConsoleUI::display_message(const std::string& message) {
    bgf::ConsoleUI<char>::display_message(message);
}

void WordTTTConsoleUI::display_message(const std::string& prefix, const std::string& word) const {
    std::cout << prefix << word << "\n";
}