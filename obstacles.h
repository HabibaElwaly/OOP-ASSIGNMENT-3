#pragma once

#include "BoardGame_Framework.h"

class ObstaclesBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = '.';
    static constexpr char OBSTACLE = '#';
    static constexpr int OBSTACLES_PER_ROUND = 2;

    std::mt19937 rng{ std::random_device{}() };

    int count_direction(int x, int y, int dx, int dy, char symbol) const;
    int count_empty() const;
    void add_random_obstacles(int count);

public:
    ObstaclesBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class ObstaclesConsoleUI : public bgf::ConsoleUI<char> {
public:
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};