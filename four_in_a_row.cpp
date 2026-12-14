#include "four_in_a_row.h"

#include <cstdlib>

// ===================== FourInARowBoard =====================

FourInARowBoard::FourInARowBoard() : bgf::Board<char>(6, 7, BLANK) {}

int FourInARowBoard::lowest_empty_row(int column) const {
    if (column < 0 || column >= columns) return -1;
    for (int i = rows - 1; i >= 0; --i)
        if (board[i][column] == BLANK) return i;
    return -1;
}

bool FourInARowBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    // Only the bottom-most empty square of a column is legal
    if (!in_bounds(x, y) || x != lowest_empty_row(y)) return false;

    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}

int FourInARowBoard::count_direction(int x, int y, int dx, int dy, char symbol) const {
    int count = 0;
    x += dx;
    y += dy;
    while (in_bounds(x, y) && board[x][y] == symbol) {
        ++count;
        x += dx;
        y += dy;
    }
    return count;
}

bool FourInARowBoard::is_win(const bgf::Player<char>& player) const {
    char symbol = player.get_symbol();
    // Horizontal, vertical, diagonal, anti-diagonal
    const int directions[4][2] = { {0,1}, {1,0}, {1,1}, {1,-1} };

    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] != symbol) continue;
            for (const auto& d : directions)
                if (1 + count_direction(i, j, d[0], d[1], symbol) >= 4)
                    return true;
        }
    return false;
}

bool FourInARowBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == rows * columns && !is_win(player);
}

std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int j = 0; j < columns; ++j) {
        int row = lowest_empty_row(j);
        if (row != -1) moves.emplace_back(row, j, symbol);
    }
    return moves;
}

// ===================== FourInARowConsoleUI =====================

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInARowConsoleUI::setup_players() {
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

std::optional<bgf::Move<char>> FourInARowConsoleUI::get_human_move(const bgf::Player<char>& player) {
    auto game = dynamic_cast<const FourInARowBoard*>(player.get_board_ptr());
    if (!game) return std::nullopt;

    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter column (0-6): ";
    while (true) {
        int column;
        if (!(std::cin >> column)) {
            if (std::cin.eof()) std::exit(0);
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Enter a number (0-6): ";
            continue;
        }
        int row = game->lowest_empty_row(column);
        if (row != -1)
            return bgf::Move<char>(row, column, player.get_symbol());
        std::cout << "Column is full or out of range. Try another (0-6): ";
    }
}
