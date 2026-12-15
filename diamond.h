#pragma once

#include "BoardGame_Framework.h"

class DiamondBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = '.';
    static constexpr char OUTSIDE = ' '; // cells that are not part of the diamond
    static constexpr int DIAMOND_CELLS = 13;

    // True if a line of 'length' marks of 'symbol' exists in direction (dx, dy)
    bool has_line(char symbol, int length, int dx, int dy) const;

public:
    DiamondBoard();

    // Is (x, y) inside the diamond shape?
    bool in_diamond(int x, int y) const;

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class DiamondConsoleUI : public bgf::ConsoleUI<char> {
public:
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};