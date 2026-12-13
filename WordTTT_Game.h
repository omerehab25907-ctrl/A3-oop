#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <unordered_set>
#include <vector>

class WordTTTBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    std::unordered_set<std::string> dictionary;

    void load_dictionary(const std::string& filename);
    std::string normalize_word(const std::string& word) const;
    bool has_valid_word_on_board() const;

public:
    explicit WordTTTBoard(const std::string& dict_file = "dic.txt");

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    bool is_valid_word(const std::string& word) const;
    bool is_valid_word(char c1, char c2, char c3) const;
};

class WordTTTRandomPlayer : public bgf::RandomPlayer<char> {
public:
    WordTTTRandomPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

class WordTTTConsoleUI : public bgf::ConsoleUI<char> {
public:
    WordTTTConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;

    void display_message(const std::string& message) override;
    void display_message(const std::string& prefix, const std::string& word) const;
};