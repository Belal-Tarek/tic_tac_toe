#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <ctime>
#include <cstdlib>
using namespace std ;

enum Difficulty { EASY, HARD };

class Board {
private:
    char grid[3][3];

public:
    Board() {
        reset();
    }

    int getSize() const {
        return 3;
    }

    char getCell(int row, int col) const {
        if (row < 0 || row >= 3 || col < 0 || col >= 3) {
            return ' ';
        }
        return grid[row][col];
    }

    void reset() {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                grid[i][j] = ' ';
            }
        }
    }

    bool isValidMove(int row, int col) const {
        if (row < 0 || row >= 3 || col < 0 || col >= 3) {
            return false;
        }
        if (grid[row][col] == ' ') {
            return true;
        }
        return false;
    }

    bool makeMove(int row, int col, char symbol) {
        if (!isValidMove(row, col)) {
            return false;
        }
        grid[row][col] = symbol;
        return true;
    }

    bool isFull() const {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (grid[i][j] == ' ') {
                    return false;
                }
            }
        }
        return true;
    }

    bool checkWin(char symbol) const {
        for (int i = 0; i < 3; i++) {
            if (grid[i][0] == symbol && grid[i][1] == symbol && grid[i][2] == symbol) {
                return true;
            }
        }
        for (int j = 0; j < 3; j++) {
            if (grid[0][j] == symbol && grid[1][j] == symbol && grid[2][j] == symbol) {
                return true;
            }
        }
        if (grid[0][0] == symbol && grid[1][1] == symbol && grid[2][2] == symbol) {
            return true;
        }
        if (grid[0][2] == symbol && grid[1][1] == symbol && grid[2][0] == symbol) {
            return true;
        }
        return false;
    }
    void display() const{
        cout<< "    1   2   3\n";
        for(int i= 0;i< 3; i++){
            cout<< i+1 << "   ";
            for(int j= 0;j< 3; j++){
                cout<< grid[i][j];
                if(j< 2) cout<< " | ";
            }
            cout<< "\n";
            if(i< 2) cout<< "   ---+---+---\n";
        }
    }
};

/// abstract class, and it is the parent of AIPlayer , HumanPlayer classes
class Player {
private:
    string name;
    char symbol;

public:
    Player(string &n, char &s) {
        name = n;
        symbol = s;
    }
    
    virtual ~Player() {}

    string getName() const{
        return name;
    }
    void setName(string n){
        name= n;
    }
    char getSymbol()const{
        return symbol;
    }
    virtual void getMove(int &row,int &col)= 0;
};

class AIPlayer : public Player {

private:
    Difficulty difficulty;

public:
    AIPlayer(string name, char symbol, Difficulty difficulty)
        : Player(name, symbol), difficulty(difficulty) {
    }

    void setDifficulty(Difficulty difficulty) {
        this->difficulty = difficulty;
    }

void getMove(int &row, int &col) override {
    row = -1;
    col = -1;
}

void getRandomMove(Board &board, int &row, int &col) {
    vector<pair<int, int>> emptyCells;

    for (int r = 0; r < board.getSize(); r++) {
        for (int c = 0; c < board.getSize(); c++) {
            if (board.getCell(r, c) == ' ') {
                emptyCells.push_back(make_pair(r, c));
            }
        }
    }

    if (emptyCells.empty()) {
        row = -1;
        col = -1;
        return;
    }

    int index = rand() % emptyCells.size();

    row = emptyCells[index].first;
    col = emptyCells[index].second;
}


    // +10 win, -10 loss, 0 otherwise
    int evaluateBoard(const Board &board) const {
        char me = getSymbol();
        char opponent = (me == 'X') ? 'O' : 'X';

        if (board.checkWin(me)) return 10;
        if (board.checkWin(opponent)) return -10;
        return 0;
    }

    // try all moves and return the best score
    int minimax(const Board &board, bool isMaximizing) const {
        char me = getSymbol();
        char opponent = (me == 'X') ? 'O' : 'X';

        if (board.checkWin(me)) return 10;
        if (board.checkWin(opponent)) return -10;
        if (board.isFull()) return 0;

        int best;

        if (isMaximizing) {
            best = -1000;
            for (int r = 0; r < board.getSize(); ++r) {
                for (int c = 0; c < board.getSize(); ++c) {
                    char cell = board.getCell(r, c);
                    if (cell == me || cell == opponent) continue;
                    Board next(board);
                    next.makeMove(r, c, me);
                    int score = minimax(next, false);
                    if (score > best) best = score;
                }
            }
        } else {
            best = 1000;
            for (int r = 0; r < board.getSize(); ++r) {
                for (int c = 0; c < board.getSize(); ++c) {
                    char cell = board.getCell(r, c);
                    if (cell == me || cell == opponent) continue;
                    Board next(board);
                    next.makeMove(r, c, opponent);
                    int score = minimax(next, true);
                    if (score < best) best = score;
                }
            }
        }

        return best;
    }

    // pick the empty cell with the highest score
    void getBestMove(Board &board, int &row, int &col) const {
        char me = getSymbol();
        char opponent = (me == 'X') ? 'O' : 'X';

        int bestScore = -1000;
        row = -1;
        col = -1;

        for (int r = 0; r < board.getSize(); ++r) {
            for (int c = 0; c < board.getSize(); ++c) {
                char cell = board.getCell(r, c);
                if (cell == me || cell == opponent) continue;
                Board next(board);
                next.makeMove(r, c, me);
                int score = minimax(next, false);
                if (score > bestScore) {
                    bestScore = score;
                    row = r;
                    col = c;
                }
            }
        }

        if (row == -1) {
            row = 0;
            col = 0;
        }
    }
};

class HumanPlayer : public Player {
public:
    HumanPlayer(string name, char symbol) : Player(name, symbol) {
    }

    void getMove(int &row, int &col) override {
        string line;

        while (true) {
            cout << getName() << "(" << getSymbol() << "),enter row and column(1-3)";

            if (!getline(cin, line)) {
                row = -1;
                col = -1;
                return;
            }
            stringstream ss(line);
            int r, c;
            char extra;

            if ((ss >> r >> c) && !(ss >> extra)) {
                if (r >= 1 && r <= 3 && c >= 1 && c <= 3) {
                    row = r - 1;
                    col = c - 1;
                    return;
                }
            }
            cout << "Invalid input.please enter two numbers between 1 and 3\n";
        }
    }
};

class Game {
private:
    Board board;
    Player *player1;
    Player *player2;
    Player *currentPlayer;
    Player *winner;
    bool exitRequested;

    // private helper function PlayRound()
    void playRound() {
        reset();

        while (true) {
            board.display();

            AIPlayer *ai = dynamic_cast<AIPlayer *>(currentPlayer);
            if (ai != nullptr) {
                handleAIMove(ai);
            } else {
                handleHumanMove(currentPlayer);
            }

            if (checkGameEnd()) {
                break;
            }

            switchPlayer();
        }
    }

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

    void start() {
        while (true) {
            showMenu();
            if (exitRequested) {
                cout << "Thanks for playing. Goodbye!\n";
                return;
            }

            bool playAgain = true;
            while (playAgain) {
                playRound();
                board.display();
                displayResult();

                while (true) {
                    cout << "Play again? (y/n): ";
                    string input;
                    if (!getline(cin, input)) {
                        exitRequested = true;
                        return;
                    }

                    if (input.length() == 1 && (input[0] == 'y' || input[0] == 'Y')) {
                        playAgain = true;
                        break;
                    } else if (input.length() == 1 && (input[0] == 'n' || input[0] == 'N')) {
                        playAgain = false;
                        break;
                    }
                }
            }
        }
    }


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
            } else {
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
                    setupPvP();
                    return;
                case 2:
                    delete player1;
                    player1 = nullptr;
                    delete player2;
                    player2 = nullptr;
                    winner = nullptr;
                    currentPlayer = nullptr;
                    setupPvC(EASY);
                    return;
                case 3:
                    delete player1;
                    player1 = nullptr;
                    delete player2;
                    player2 = nullptr;
                    winner = nullptr;
                    currentPlayer = nullptr;
                    setupPvC(HARD);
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

    void setupPvP() {
        string player1Name;
        string player2Name;

        cout << "Enter name for Player1 (X):" << endl;
        getline(cin, player1Name);
        player1Name = player1Name.empty() ? "Player1" : player1Name;

        cout << "Enter name for Player2 (X):" << endl;
        getline(cin, player2Name);
        player2Name = player2Name.empty() ? "Player2" : player2Name;

        player1 = new HumanPlayer(player1Name, 'X');
        player2 = new HumanPlayer(player2Name, 'O');
    }

    void setupPvC(Difficulty difficulty) {
        string player1Name;

        cout << "Enter name for Player1 (X):" << endl;
        getline(cin, player1Name);
        player1Name = player1Name.empty() ? "Player1" : player1Name;

        player1 = new HumanPlayer(player1Name, 'X');
        player2 = new AIPlayer("Computer", 'O', difficulty);
    }

    void switchPlayer() {
        if (currentPlayer == player1) {
            currentPlayer = player2;
        } else {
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
