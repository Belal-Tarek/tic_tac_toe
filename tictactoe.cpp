#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <ctime>
#include <cstdlib>
using namespace std ;

enum Difficulty { EASY, HARD };

class Board {
};

/// abstract class, and it is the parent of AIPlayer , HumanPlayer classes
class Player {
};

class AIPlayer : public Player {
};

class HumanPlayer : public Player {
};

class Game {
private:
    Board board;
    Player *player1;
    Player *player2;
    Player *currentPlayer;
    Player *winner;
    bool exitRequested;

public:
    Game() {
        player1 = nullptr;
        player2 = nullptr;
        winner = nullptr;
        currentPlayer = nullptr;
        exitRequested = false;
        srand(time(nullptr));
    }

    ~Game() {
        if (player1) {
            delete player1;
            player1 = nullptr;
        }
        if (player2) {
            delete player2;
            player2 = nullptr;
        }
        currentPlayer = nullptr;
        winner = nullptr;
    }

    Game(const Game &) = delete;

    Game &operator=(const Game &) = delete;

    void showMenu() {
        string input;
        int choice;
        do {
            cout << "TIC-TAC-TOE GAME\n";
            cout << "================\n";
            cout << "1. Player vs Player\n";
            cout << "2. Player vs Computer (Easy)\n";
            cout << "3. Player vs Computer (Hard)\n";
            cout << "4. Exit\n\n";
            cout << "Select game mode: ";

            getline(cin, input);

            if (input.length() == 1) {
                choice = input[0] - '0';
                if (choice < 1 || choice > 4) {
                    cout << "Invalid choice. Please select 1-4.\n\n";
                    continue;
                }
            }else {
                cout << "Invalid choice. Please select 1-4.\n\n";
                continue;
            }


            switch (choice) {
                case 1:
                    delete player1;
                    player1 = nullptr;
                    delete player2;
                    player2 = nullptr;
                    winner = nullptr;
                    currentPlayer = nullptr;
                    setUpPvP();
                    return;
                case 2:
                    delete player1;
                    player1 = nullptr;
                    delete player2;
                    player2 = nullptr;
                    winner = nullptr;
                    currentPlayer = nullptr;
                    setUpPvc(EASY);
                    return;
                case 3:
                    delete player1;
                    player1 = nullptr;
                    delete player2;
                    player2 = nullptr;
                    winner = nullptr;
                    currentPlayer = nullptr;
                    setUpPvc(HARD);
                    return;
                case 4:
                    delete player1;
                    player1 = nullptr;
                    delete player2;
                    player2 = nullptr;
                    winner = nullptr;
                    currentPlayer = nullptr;
                    exitRequested = true;
                    return;
                default:
                    cout << "Invalid choice. Please select 1-4.\n\n";
            }
        } while (!exitRequested);
    }

    void setUpPvP() {
    }

    void setUpPvc(Difficulty difficulty) {
    }

    void switchPlayer () {
        if (currentPlayer == player1) {
            currentPlayer = player2;
        }else {
            currentPlayer = player1;
        }

    }

    void handleHumanMove(Player *player) {
        int row, col;
        player->getMove(row, col);
        while (!board.makeMove(row, col, player->getSymbol())) {
            cout << "Invalid move. Try again.\n";
            player->getMove(row, col);
        }
    }

    void handleAIMove(AIPlayer *aiPlayer) {
        int row, col;
        aiPlayer->getMove(row, col);
        board.makeMove(row, col, aiPlayer->getSymbol());
    }

    // call after a move and before switchPlayer()
    bool checkGameEnd() {
        if (board.checkWin(currentPlayer->getSymbol())) {
            winner = currentPlayer;
            return true;
        }
        return board.isFull();
    }

    void displayResult() const {
        board.display();
        if (winner) {
            cout << winner->getName() << " (" << winner->getSymbol() << ") wins!\n";
        } else {
            cout << "It's a draw!\n";
        }
    }

    // same players, empty board, player1 starts
    void reset() {
        board.reset();
        winner = nullptr;
        currentPlayer = player1;
    }
};


int main() {
}
