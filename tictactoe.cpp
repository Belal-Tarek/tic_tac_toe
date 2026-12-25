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
public:
    Game();
    ~Game();
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;
private:
};


int main() {
}
