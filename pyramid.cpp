#include "pyramid.h"

PyramidBoard::PyramidBoard() : bgf::Board<char>(3, 5, BLANK) {}

bool PyramidBoard::valid_cell(int r, int c) {
    if (r == 0) return c == 2;
    if (r == 1) return c >= 1 && c <= 3;
    if (r == 2) return c >= 0 && c <= 4;
    return false;
}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    if (!valid_cell(x, y) || board[x][y] != BLANK) return false;
    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}

bool PyramidBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    if (!valid_cell(x, y) || board[x][y] == BLANK) return false;
    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool PyramidBoard::has_three(char s) const {
    static const int lines[8][3][2] = {
        {{1,1},{1,2},{1,3}},
        {{2,0},{2,1},{2,2}},
        {{2,1},{2,2},{2,3}},
        {{2,2},{2,3},{2,4}},
        {{0,2},{1,2},{2,2}},
        {{0,2},{1,1},{2,0}},
        {{0,2},{1,3},{2,4}},
        {{0,2},{0,2},{0,2}}  // placeholder, replaced below
    };
    for (int i = 0; i < 7; ++i)
        if (board[lines[i][0][0]][lines[i][0][1]] == s &&
            board[lines[i][1][0]][lines[i][1][1]] == s &&
            board[lines[i][2][0]][lines[i][2][1]] == s)
            return true;
    return false;
}

bool PyramidBoard::is_win(const bgf::Player<char>& p) const {
    return has_three(p.get_symbol());
}

bool PyramidBoard::is_draw(const bgf::Player<char>& p) const {
    return n_moves == 9 && !is_win(p);
}

std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 5; ++c)
            if (valid_cell(r, c) && board[r][c] == BLANK)
                moves.emplace_back(r, c, symbol);
    return moves;
}

std::unique_ptr<bgf::Board<char>> PyramidBoard::clone() const {
    return std::make_unique<PyramidBoard>(*this);
}

std::vector<std::vector<char>> PyramidBoard::get_display_matrix() const {
    auto m = board;
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 5; ++c)
            if (!valid_cell(r, c)) m[r][c] = '#';   // mark unused cells
    return m;
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> PyramidConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    const char sym[2] = { 'X', 'O' };
    const std::string label[2] = { "Player 1 (X)", "Player 2 (O)" };
    for (int i = 0; i < 2; ++i) {
        std::string name = prompt_player_name(label[i]);
        bgf::PlayerType type = prompt_player_type(label[i]);
        if (type == bgf::PlayerType::HUMAN)
            players[i] = std::make_shared<bgf::Player<char>>(name, sym[i], type);
        else
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, sym[i]); // TODO: Smart AI
    }
    return players;
}

std::optional<bgf::Move<char>> PyramidConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    std::cout << player.get_name() << " (" << player.get_symbol() << "), enter row col: ";
    if (!(std::cin >> r >> c)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}