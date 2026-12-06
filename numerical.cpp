#include "numerical.h"
#include <iostream>
#include <limits>


NumericalBoard::NumericalBoard()
    : bgf::Board<int>(3, 3, 0) {
}

bool NumericalBoard::check_line(int a, int b, int c) const {
    return (a != 0 && b != 0 && c != 0 && (a + b + c == 15));
}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int val = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != 0 || val < 1 || val > 9 || used[val]) {
        return false;
    }

    bool odd_turn = (n_moves % 2 == 0);
    bool odd_val = (val % 2 != 0);
    if (odd_turn != odd_val) {
        return false;
    }

    board[x][y] = val;
    used[val] = true;
    ++n_moves;
    return true;
}

bool NumericalBoard::undo_move(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int val = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] == 0) {
        return false;
    }

    board[x][y] = 0;
    if (val >= 1 && val <= 9) used[val] = false;
    --n_moves;
    return true;
}

bool NumericalBoard::is_win(const bgf::Player<int>& player) const {
    for (int i = 0; i < 3; ++i) {
        if (check_line(board[i][0], board[i][1], board[i][2]) ||
            check_line(board[0][i], board[1][i], board[2][i])) {
            return true;
        }
    }
    return check_line(board[0][0], board[1][1], board[2][2]) ||
           check_line(board[0][2], board[1][1], board[2][0]);
}

bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<int>> NumericalBoard::clone() const {
    return std::make_unique<NumericalBoard>(*this);
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;
    bool odd_turn = (n_moves % 2 == 0);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == 0) {
                for (int num = 1; num <= 9; ++num) {
                    if (!used[num] && ((num % 2 != 0) == odd_turn)) {
                        moves.push_back(bgf::Move<int>(i, j, num));
                    }
                }
            }
        }
    }
    return moves;
}

// ================= NumericalConsoleUI =================

NumericalConsoleUI::NumericalConsoleUI()
    : bgf::ConsoleUI<int>(3) {
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, int symbol) -> std::shared_ptr<bgf::Player<int>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM || type == bgf::PlayerType::AI) {
            return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
        }
        return std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player 1 (Odd: 1,3,5,7,9)", 1),
        create_player("Player 2 (Even: 2,4,6,8)", 2)
    };
}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
    int x, y, val;
    std::cout << "\n" << player.get_name() << ", enter row (0-2), col (0-2), and your number: ";

    while (!(std::cin >> x >> y >> val) || x < 0 || x > 2 || y < 0 || y > 2 || val < 1 || val > 9) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row (0-2), col (0-2), and number (1-9): ";
    }

    return bgf::Move<int>(x, y, val);
}