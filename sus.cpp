#include "sus.h"

#include <cstdlib>

// ===================== SUSBoard =====================

SUSBoard::SUSBoard() : bgf::Board<char>(3, 3, BLANK) {}

int SUSBoard::count_sus(int x, int y) const {
    // All 8 lines of a 3x3 grid: 3 rows, 3 columns, 2 diagonals
    static const int lines[8][3][2] = {
        {{0,0},{0,1},{0,2}}, {{1,0},{1,1},{1,2}}, {{2,0},{2,1},{2,2}},
        {{0,0},{1,0},{2,0}}, {{0,1},{1,1},{2,1}}, {{0,2},{1,2},{2,2}},
        {{0,0},{1,1},{2,2}}, {{0,2},{1,1},{2,0}}
    };

    int count = 0;
    for (const auto& line : lines) {
        bool passes_through = false;
        for (const auto& cell : line)
            if (cell[0] == x && cell[1] == y) passes_through = true;

        if (passes_through &&
            board[line[0][0]][line[0][1]] == 'S' &&
            board[line[1][0]][line[1][1]] == 'U' &&
            board[line[2][0]][line[2][1]] == 'S')
            ++count;
    }
    return count;
}

bool SUSBoard::is_full() const {
    return n_moves == rows * columns;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
    if (symbol != 'S' && symbol != 'U') return false;

    board[x][y] = symbol;
    ++n_moves;

    // The new lines belong to the player who has just moved
    int points = count_sus(x, y);
    if (symbol == 'S') s_score += points;
    else u_score += points;

    return true;
}

int SUSBoard::get_score(char symbol) const {
    return symbol == 'S' ? s_score : u_score;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    char mine = player.get_symbol();
    char other = (mine == 'S') ? 'U' : 'S';
    return is_full() && get_score(mine) > get_score(other);
}

bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
    char mine = player.get_symbol();
    char other = (mine == 'S') ? 'U' : 'S';
    return is_full() && get_score(mine) < get_score(other);
}

bool SUSBoard::is_draw(const bgf::Player<char>&) const {
    return is_full() && s_score == u_score;
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == BLANK)
                moves.emplace_back(i, j, symbol);
    return moves;
}

// ===================== SUSConsoleUI =====================

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    const char symbols[2] = { 'S', 'U' };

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

std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    if (auto sus = dynamic_cast<const SUSBoard*>(player.get_board_ptr()))
        std::cout << "Score -> S: " << sus->get_score('S')
                  << " | U: " << sus->get_score('U') << "\n";

    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0-2): ";
    int x, y;
    while (!(std::cin >> x >> y)) {
        if (std::cin.eof()) std::exit(0);
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter two numbers: ";
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}
