#include "diamond.h"

#include <cstdlib>

// ===================== DiamondBoard =====================

DiamondBoard::DiamondBoard() : bgf::Board<char>(5, 5, OUTSIDE) {
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (in_diamond(i, j)) board[i][j] = BLANK;
}

bool DiamondBoard::in_diamond(int x, int y) const {
    return in_bounds(x, y) && std::abs(x - 2) + std::abs(y - 2) <= 2;
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_diamond(x, y) || board[x][y] != BLANK) return false;
    if (symbol != 'X' && symbol != 'O') return false;

    board[x][y] = symbol;
    ++n_moves;
    return true;
}

bool DiamondBoard::has_line(char symbol, int length, int dx, int dy) const {
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j) {
            bool all = true;
            for (int k = 0; k < length && all; ++k) {
                int x = i + k * dx;
                int y = j + k * dy;
                if (!in_bounds(x, y) || board[x][y] != symbol) all = false;
            }
            if (all) return true;
        }
    return false;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    char symbol = player.get_symbol();
    // horizontal, vertical, diagonal, anti-diagonal
    const int dirs[4][2] = { {0,1}, {1,0}, {1,1}, {1,-1} };

    bool three[4], four[4];
    for (int d = 0; d < 4; ++d) {
        three[d] = has_line(symbol, 3, dirs[d][0], dirs[d][1]);
        four[d]  = has_line(symbol, 4, dirs[d][0], dirs[d][1]);
    }

    // A line of 3 and a line of 4 in different directions. Two lines in different
    // directions can share at most one cell, so the "one common mark" rule always holds.
    for (int a = 0; a < 4; ++a)
        for (int b = 0; b < 4; ++b)
            if (a != b && three[a] && four[b]) return true;
    return false;
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == DIAMOND_CELLS && !is_win(player);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == BLANK)
                moves.emplace_back(i, j, symbol);
    return moves;
}

// ===================== DiamondConsoleUI =====================

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    const char symbols[2] = { 'X', 'O' };

    for (int i = 0; i < 2; ++i) {
        std::string label = "Player " + std::to_string(i + 1) + " (" + symbols[i] + ")";
        std::string name = prompt_player_name(label);

        std::cout << "Choose " << label << " type:\n"
                  << "1. Human\n"
                  << "2. Random Computer\n> ";
        int choice = 0;
        while (!(std::cin >> choice) || choice < 1 || choice > 2) {
            if (std::cin.eof()) std::exit(0);
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Enter 1 or 2: ";
        }

        if (choice == 2)
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        else
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
    }
    return players;
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0-4, inside the diamond): ";
    int x, y;
    while (!(std::cin >> x >> y)) {
        if (std::cin.eof()) std::exit(0);
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter two numbers: ";
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}