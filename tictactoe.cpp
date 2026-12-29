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
       Board(){
          reset();
       }
      int getSize() const{
        return 3;
      }
      char getCell(int row,int col) const{
        if(row< 0 || row >=3 || col< 0 || col >=3){
            return' ';
        }
        return grid[row][col];
      }
      void reset(){
        for(int i=0;i < 3;i++){
            for(int j= 0;j < 3;j++){
                grid[i][j]= ' ';
            }
        }
      }
      bool isValidMove(int row,int col) const{
        if(row< 0 || row>= 3 || col< 0 || col>= 3){
            return false;
        }
        if(grid[row][col]== ' '){
            return true;
        }
        return false;
      }
      bool makeMove(int row,int col,char symbol){
        if(!isValidMove(row,col)){
            return false; 
        }
        grid[row][col]= symbol;
        return true;
      }
      bool isFull() const{
        for(int i=0;i < 3;i++){
            for(int j=0; j< 3; j++){
                if(grid[i][j]== ' '){
                    return false;
                }
            }

        }
        return true;
      }
      bool checkWin(char symbol) const{
        for(int i=0; i< 3; i++){
            if(grid[i][0]== symbol && grid[i][1]== symbol && grid[i][2]== symbol){
                return true;
            }
        }
        for(int j=0; j<3; j++){
            if(grid[0][j]== symbol && grid[1][j]== symbol &&grid[2][j]== symbol){
                return true;
            }
        }
        if(grid[0][0]== symbol && grid[1][1]== symbol &&grid[2][2]== symbol){
                return true;

      }
      if(grid[0][2]== symbol && grid[1][1]== symbol &&grid[2][0]== symbol){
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
Player(string n,char s){
    name= n;
    symbol= s;
}
virtual ~Player(){}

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
};

class HumanPlayer : public Player {
public:
   HumanPlayer(string name,char symbol): Player(name,symbol){
   }

   void getMove(int &row, int &col) override{
    string line;

    while(true){
        cout<< getName()<<"(" << getSymbol() << "),enter row and column(1-3)";
        
        if(!getline(cin,line)){
            row= -1;
            col= -1;
            return;
        }
        stringstream ss(line);
        int r,c;
        char extra;

        if((ss >> r >>c) && !(ss >> extra)){
            if(r >=1 && r<=3 &&c >=1 &&c <= 3){
                row= r-1;
                col= c-1;
                return;
            }
        }
        cout<<"Invalid input.please enter two numbers between 1 and 3\n"; 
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
};


int main() {
}
