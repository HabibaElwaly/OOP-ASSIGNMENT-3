#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "memory.h"
#include "numerical.h"
#include "5x5.h"
#include "Word.h"
#include "sus.h"
#include "four_in_a_row.h"
#include "diamond.h"
#include "misere.h"
#include "obstacles.h"
#include "4x4.h"
#include "pyramid.h"
#include <iostream>

void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_memory() {
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_numerical() {
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<NumericalBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_5x5() {
    auto ui = std::make_shared<FiveByFiveConsoleUI>();
    auto board = std::make_shared<FiveByFiveBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_word() {
    auto ui = std::make_shared<WordConsoleUI>();
    auto board = std::make_shared<WordBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_sus() {
    auto board = std::make_shared<SUSBoard>();
    auto ui = std::make_shared<SUSConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();

    std::cout << "Final score -> " << players[0]->get_name() << " (S): " << board->get_score('S')
              << " | " << players[1]->get_name() << " (U): " << board->get_score('U') << "\n";
}

void play_four_in_a_row() {
    auto board = std::make_shared<FourInARowBoard>();
    auto ui = std::make_shared<FourInARowConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_misere() {
    auto board = std::make_shared<MisereBoard>();
    auto ui = std::make_shared<MisereConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_diamond() {
    auto board = std::make_shared<DiamondBoard>();
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_obstacles() {
    auto board = std::make_shared<ObstaclesBoard>();
    auto ui = std::make_shared<ObstaclesConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}
void play_4x4() {
    auto board = std::make_shared<FourByFourBoard>();
    auto ui = std::make_shared<FourByFourUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_pyramid() {
    auto board = std::make_shared<PyramidBoard>();
    auto ui = std::make_shared<PyramidConsoleUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << " 1. Classic X-O (3x3)\n"
            << " 2. SUS\n"
            << " 3. Four-in-a-row\n"
            << " 4. 5x5 Tic-Tac-Toe\n"
            << " 5. Word Game\n"
            << " 6. Misere Tic-Tac-Toe\n"
            << " 7. Diamond Tic-Tac-Toe\n"
            << " 8. 4x4 Tic-Tac-Toe\n"
            << " 9. Pyramid Tic-Tac-Toe\n"
            << " 10. Numerical Tic-Tac-Toe\n"
            << " 11. Memory Tic-Tac-Toe\n"
            << " 12. Obstacles Tic-Tac-Toe\n"
            << " 0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
        case 1:
            play_xo();
            break;
        case 2:
            play_sus();
            break;
        case 3:
            play_four_in_a_row();
            break;
        case 4:
            play_5x5();
            break;
        case 5:
            play_word();
            break;
        case 6:
            play_misere();
            break;
        case 7:
            play_diamond();
            break;
        case 8:
               play_4x4();
            break;
        case 9:
            play_pyramid();
            break;
        case 10:
            play_numerical();
            break;
        case 11:
            play_memory();
            break;
        case 12:
            play_obstacles();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}