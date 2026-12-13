#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class FiveByFiveBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr int MAX_MOVES = 24;

    int count_three_in_a_row(char symbol) const;

public:
    FiveByFiveBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    int count_three_in_a_row(const bgf::Player<char>& player) const;
    bool is_finished() const;
    bool is_finished(int moves_count) const;
};

class FiveByFiveRandomPlayer : public bgf::RandomPlayer<char> {
public:
    FiveByFiveRandomPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

class FiveByFiveConsoleUI : public bgf::ConsoleUI<char> {
public:
    FiveByFiveConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;

    void display_message(const std::string& message) override;
    void display_message(const std::string& title, int score) const;
};