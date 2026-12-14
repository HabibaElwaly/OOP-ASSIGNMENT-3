#pragma once
 
#include "BoardGame_Framework.h"
 
class SUSBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = '.';
    int s_score = 0;
    int u_score = 0;
 
    // Number of "S-U-S" lines that pass through cell (x, y)
    int count_sus(int x, int y) const;
    bool is_full() const;
 
public:
    SUSBoard();
 
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
 
    int get_score(char symbol) const;
};
 
class SUSConsoleUI : public bgf::ConsoleUI<char> {
public:
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};