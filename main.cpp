#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "memory.h"
#include "numerical.h"
#include "5x5.h"
#include "Word.h"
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
            << " 6. Misère Tic-Tac-Toe\n"
            << " 7. Diamond Tic-Tac-Toe\n"
            << " 8. 4x4 Tic-Tac-Toe\n"
            << " 9. Pyramid Tic-Tac-Toe\n"
            << " 10. Numerical Tic-Tac-Toe\n"
            << " 11. Memory Tic-Tac-Toe\n"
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
            // SUS game implementation goes here
            break;
        case 3:
            // Four-in-a-row game implementation goes here
            break;
        case 4:
            play_5x5();
            break;
        case 5:
            play_word();
            break;
        case 6:
            // Misère Tic-Tac-Toe game implementation goes here
            break;
        case 7:
            // Diamond Tic-Tac-Toe game implementation goes here
            break;
        case 8:
            // 4x4 Tic-Tac-Toe game implementation goes here
            break;
        case 9:
            // Pyramid Tic-Tac-Toe game implementation goes here
            break;
        case 10:
            play_numerical();
            break;
        case 11:
            play_memory();
            break;
        
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}