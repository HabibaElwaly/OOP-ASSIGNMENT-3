#pragma once

#include "BoardGame_Framework.h"

class FourInARowBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = '.';

    // Number of consecutive 'symbol' cells starting after (x, y) in direction (dx, dy)
    int count_direction(int x, int y, int dx, int dy, char symbol) const;

public:
    FourInARowBoard();

    // Lowest empty row in a column, or -1 if the column is full / out of range
    int lowest_empty_row(int column) const;

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class FourInARowConsoleUI : public bgf::ConsoleUI<char> {
public:
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
