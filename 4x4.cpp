#include "4x4.h"
#include <cstdlib>

FourByFourBoard::FourByFourBoard() : bgf::Board<char>(4, 4, BLANK) {
    for (int j = 0; j < 4; ++j) {
        board[0][j] = (j % 2 == 0) ? 'O' : 'X';   
        board[3][j] = (j % 2 == 0) ? 'X' : 'O';   
    }
}

bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false;

    int fx = *move.get_from_x(), fy = *move.get_from_y();
    int tx = move.get_x(),       ty = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(fx, fy) || !in_bounds(tx, ty)) return false;
    if (board[fx][fy] != sym) return false;                  
    if (board[tx][ty] != BLANK) return false;                
    if (std::abs(fx - tx) + std::abs(fy - ty) != 1) return false; 

    board[fx][fy] = BLANK;
    board[tx][ty] = sym;
    ++n_moves;
    return true;
}

bool FourByFourBoard::undo_move(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false;

    int fx = *move.get_from_x(), fy = *move.get_from_y();
    int tx = move.get_x(),       ty = move.get_y();

    if (!in_bounds(fx, fy) || !in_bounds(tx, ty)) return false;
    if (board[tx][ty] != move.get_symbol() || board[fx][fy] != BLANK) return false;

    board[fx][fy] = move.get_symbol();
    board[tx][ty] = BLANK;
    --n_moves;
    return true;
}

bool FourByFourBoard::has_three(char sym) const {
    const int dx[] = { 0, 1, 1,  1 };
    const int dy[] = { 1, 0, 1, -1 };   
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            for (int d = 0; d < 4; ++d) {
                int ex = i + 2 * dx[d], ey = j + 2 * dy[d];
                if (!in_bounds(ex, ey)) continue;
                if (board[i][j] == sym &&
                    board[i + dx[d]][j + dy[d]] == sym &&
                    board[ex][ey] == sym)
                    return true;
            }
    return false;
}

bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {
    return has_three(player.get_symbol());
}

bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves >= MAX_MOVES && !is_win(player);
}

std::vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    const int dx[] = { -1, 1, 0, 0 };
    const int dy[] = { 0, 0, -1, 1 };
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j) {
            if (board[i][j] != symbol) continue;
            for (int d = 0; d < 4; ++d) {
                int nx = i + dx[d], ny = j + dy[d];
                if (in_bounds(nx, ny) && board[nx][ny] == BLANK)
                    moves.emplace_back(nx, ny, symbol, i, j);   
            }
        }
    return moves;
}

std::unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const {
    return std::make_unique<FourByFourBoard>(*this);
}

// ---------------- UI ----------------

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourByFourUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    const char symbols[2] = { 'X', 'O' };
    const std::string labels[2] = { "Player 1 (X)", "Player 2 (O)" };

    for (int i = 0; i < 2; ++i) {
        std::string name = prompt_player_name(labels[i]);
        bgf::PlayerType type = prompt_player_type(labels[i]);

        if (type == bgf::PlayerType::HUMAN)
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], type);
        else
            // TODO: for PlayerType::AI, plug in your minimax player here
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
    }
    return players;
}

std::optional<bgf::Move<char>> FourByFourUI::get_human_move(const bgf::Player<char>& player) {
    int fx, fy, tx, ty;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter: from_row from_col to_row to_col: ";
    if (!(std::cin >> fx >> fy >> tx >> ty)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;     
    }
    return bgf::Move<char>(tx, ty, player.get_symbol(), fx, fy);
}