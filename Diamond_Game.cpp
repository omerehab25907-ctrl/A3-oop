#include "Diamond_Game.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>

bool DiamondBoard::is_valid_cell(int r, int c) {
    if (r < 0 || r >= 7 || c < 0 || c >= 7) return false;
    return (std::abs(r - 3) + std::abs(c - 3)) <= 3;
}

DiamondBoard::DiamondBoard() : bgf::Board<char>(7, 7, ' ') {
    for (int r = 0; r < 7; ++r) {
        for (int c = 0; c < 7; ++c) {
            board[r][c] = is_valid_cell(r, c) ? '.' : ' ';
        }
    }
}

bool DiamondBoard::is_full() const {
    return n_moves >= 25;
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    if (!is_valid_cell(r, c) || board[r][c] != '.') {
        return false;
    }
    board[r][c] = move.get_symbol();
    ++n_moves;
    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    if (!is_valid_cell(r, c) || board[r][c] == '.') {
        return false;
    }
    board[r][c] = '.';
    --n_moves;
    return true;
}

bool DiamondBoard::check_symbol_win(char symbol) const {
    const int dr[4] = { 0, 1, 1, 1 };
    const int dc[4] = { 1, 0, 1, -1 };

    bool has_len3[4] = { false, false, false, false };
    bool has_len4[4] = { false, false, false, false };

    for (int d = 0; d < 4; ++d) {
        for (int r = 0; r < 7; ++r) {
            for (int c = 0; c < 7; ++c) {
                if (!is_valid_cell(r, c) || board[r][c] != symbol) continue;

                int prev_r = r - dr[d];
                int prev_c = c - dc[d];
                if (is_valid_cell(prev_r, prev_c) && board[prev_r][prev_c] == symbol) {
                    continue;
                }

                int len = 0;
                int cr = r, cc = c;
                while (is_valid_cell(cr, cc) && board[cr][cc] == symbol) {
                    ++len;
                    cr += dr[d];
                    cc += dc[d];
                }

                if (len >= 3) has_len3[d] = true;
                if (len >= 4) has_len4[d] = true;
            }
        }
    }

    for (int d1 = 0; d1 < 4; ++d1) {
        for (int d2 = 0; d2 < 4; ++d2) {
            if (d1 != d2 && has_len3[d1] && has_len4[d2]) {
                return true;
            }
        }
    }
    return false;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    return check_symbol_win(player.get_symbol());
}

bool DiamondBoard::is_lose(const bgf::Player<char>& player) const {
    (void)player;
    return false;
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    (void)player;
    return is_full() && !check_symbol_win('X') && !check_symbol_win('O');
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return std::make_unique<DiamondBoard>(*this);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < 7; ++r) {
        for (int c = 0; c < 7; ++c) {
            if (is_valid_cell(r, c) && board[r][c] == '.') {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    std::sort(moves.begin(), moves.end(), [](const bgf::Move<char>& a, const bgf::Move<char>& b) {
        int dist_a = std::abs(a.get_x() - 3) + std::abs(a.get_y() - 3);
        int dist_b = std::abs(b.get_x() - 3) + std::abs(b.get_y() - 3);
        return dist_a < dist_b;
        });
    return moves;
}

DiamondAIPlayer::DiamondAIPlayer(const std::string& name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

char DiamondAIPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

int DiamondAIPlayer::evaluate_board(const DiamondBoard& b) const {
    char ai_sym = symbol;
    char opp_sym = opponent_symbol();

    if (b.check_symbol_win(ai_sym)) return 100000;
    if (b.check_symbol_win(opp_sym)) return -100000;

    int score = 0;
    const int dr[4] = { 0, 1, 1, 1 };
    const int dc[4] = { 1, 0, 1, -1 };

    for (int r = 0; r < 7; ++r) {
        for (int c = 0; c < 7; ++c) {
            if (!DiamondBoard::is_valid_cell(r, c)) continue;
            int center_bonus = 6 - (std::abs(r - 3) + std::abs(c - 3));
            if (b.get_cell(r, c) == ai_sym) score += center_bonus * 3;
            else if (b.get_cell(r, c) == opp_sym) score -= center_bonus * 3;
        }
    }

    for (int d = 0; d < 4; ++d) {
        for (int r = 0; r < 7; ++r) {
            for (int c = 0; c < 7; ++c) {
                char cell = b.get_cell(r, c);
                if (cell != ai_sym && cell != opp_sym) continue;

                int prev_r = r - dr[d], prev_c = c - dc[d];
                if (DiamondBoard::is_valid_cell(prev_r, prev_c) && b.get_cell(prev_r, prev_c) == cell)
                    continue;

                int len = 0;
                int cr = r, cc = c;
                while (DiamondBoard::is_valid_cell(cr, cc) && b.get_cell(cr, cc) == cell) {
                    ++len;
                    cr += dr[d];
                    cc += dc[d];
                }

                int pts = (len >= 4) ? 500 : (len == 3) ? 150 : (len == 2) ? 25 : 0;
                if (cell == ai_sym) score += pts;
                else score -= static_cast<int>(pts * 1.2);
            }
        }
    }
    return score;
}

int DiamondAIPlayer::alphabeta(DiamondBoard& b, int depth, int alpha, int beta, bool is_maximizing) {
    char ai_sym = symbol;
    char opp_sym = opponent_symbol();

    if (b.check_symbol_win(ai_sym)) return 100000 + depth;
    if (b.check_symbol_win(opp_sym)) return -100000 - depth;
    if (b.is_full() || depth == 0) {
        return evaluate_board(b);
    }

    if (is_maximizing) {
        int max_eval = std::numeric_limits<int>::min();
        for (const auto& mv : b.get_valid_moves(ai_sym)) {
            b.update_board(mv);
            int eval = alphabeta(b, depth - 1, alpha, beta, false);
            b.undo_move(mv);
            max_eval = std::max(max_eval, eval);
            alpha = std::max(alpha, eval);
            if (beta <= alpha) break;
        }
        return max_eval;
    }
    else {
        int min_eval = std::numeric_limits<int>::max();
        for (const auto& mv : b.get_valid_moves(opp_sym)) {
            b.update_board(mv);
            int eval = alphabeta(b, depth - 1, alpha, beta, true);
            b.undo_move(mv);
            min_eval = std::min(min_eval, eval);
            beta = std::min(beta, eval);
            if (beta <= alpha) break;
        }
        return min_eval;
    }
}

std::optional<bgf::Move<char>> DiamondAIPlayer::choose_move() {
    const bgf::Board<char>* base_ptr = this->get_board_ptr();
    if (!base_ptr) return std::nullopt;

    auto cloned = base_ptr->clone();
    auto* sim_board = dynamic_cast<DiamondBoard*>(cloned.get());
    if (!sim_board) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    int alpha = std::numeric_limits<int>::min();
    int beta = std::numeric_limits<int>::max();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& mv : sim_board->get_valid_moves(symbol)) {
        sim_board->update_board(mv);
        int score = alphabeta(*sim_board, MAX_DEPTH - 1, alpha, beta, false);
        sim_board->undo_move(mv);

        if (score > best_score) {
            best_score = score;
            best_move = mv;
        }
        alpha = std::max(alpha, best_score);
    }
    return best_move;
}

DiamondConsoleUI::DiamondConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        if (type == bgf::PlayerType::AI) {
            return std::make_shared<DiamondAIPlayer>(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter row and col inside diamond (0 to 6): ";
    if (!(std::cin >> r >> c)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}