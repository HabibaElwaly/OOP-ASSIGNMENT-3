#include "obstacles.h"

#include <cstdlib>

// ===================== ObstaclesBoard =====================

ObstaclesBoard::ObstaclesBoard() : bgf::Board<char>(6, 6, BLANK) {}

int ObstaclesBoard::count_empty() const {
    int empty = 0;
    for (const auto& row : board)
        for (char c : row)
            if (c == BLANK) ++empty;
    return empty;
}

void ObstaclesBoard::add_random_obstacles(int count) {
    for (int k = 0; k < count; ++k) {
        std::vector<std::pair<int, int>> empty_cells;
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < columns; ++j)
                if (board[i][j] == BLANK) empty_cells.emplace_back(i, j);

        if (empty_cells.empty()) return;

        std::uniform_int_distribution<int> dist(0, static_cast<int>(empty_cells.size()) - 1);
        auto cell = empty_cells[dist(rng)];
        board[cell.first][cell.second] = OBSTACLE;
    }
}

bool ObstaclesBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
    if (symbol != 'X' && symbol != 'O') return false;

    board[x][y] = symbol;
    ++n_moves;

    // A round = one turn for each player, so obstacles appear after every even move.
    // If the move just won the game, the obstacles no longer matter.
    if (n_moves % 2 == 0)
        add_random_obstacles(OBSTACLES_PER_ROUND);

    return true;
}

int ObstaclesBoard::count_direction(int x, int y, int dx, int dy, char symbol) const {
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

bool ObstaclesBoard::is_win(const bgf::Player<char>& player) const {
    char symbol = player.get_symbol();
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

// The board is full once every cell holds a mark or an obstacle
bool ObstaclesBoard::is_draw(const bgf::Player<char>& player) const {
    return count_empty() == 0 && !is_win(player);
}

std::vector<bgf::Move<char>> ObstaclesBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == BLANK)
                moves.emplace_back(i, j, symbol);
    return moves;
}

// ===================== ObstaclesConsoleUI =====================

std::array<std::shared_ptr<bgf::Player<char>>, 2> ObstaclesConsoleUI::setup_players() {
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

std::optional<bgf::Move<char>> ObstaclesConsoleUI::get_human_move(const bgf::Player<char>& player) {
    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0-5): ";
    int x, y;
    while (!(std::cin >> x >> y)) {
        if (std::cin.eof()) std::exit(0);
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter two numbers: ";
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}