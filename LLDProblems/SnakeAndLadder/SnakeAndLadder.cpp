#include<bits/stdc++.h>

using namespace std;


// Observer pattern 
class IObserver {
public:
    virtual void update(string message) = 0;
    virtual ~IObserver() {}
};


// Sample observer implementation
class SnakeAndLadderNotifier : public IObserver {
public:
    void update(string message) {
        cout << "[NOTIFICATION] " << message << endl;
    }
};


// Dice class
class Dice {
private:
    int faces;
public:
    Dice(int faces) {
        this->faces = faces;
        srand(time(0));
    }

    int roll() {
        return (rand() % faces) + 1;
    }
};


// Base class for Snake and Ladder (both have start and end positions)
class BoardEntity {
protected:
    int startPosition;
    int endPosition;
public:
    BoardEntity(int start, int end) {
        startPosition = start;
        endPosition = end;
    }

    int getStart() {
        return startPosition;
    }

    int getEnd() {
        return endPosition;
    }

    virtual void display() = 0;
    virtual string name() = 0;
    virtual ~BoardEntity() {}
};


// Snake class
class Snake : public BoardEntity {
public:
    Snake(int start, int end) : BoardEntity(start, end) {
        if (end >= start) {
            cout << "Invalid Snake! End must be less than start." << endl;
        }
    }

    void display() override {
        cout << "Snake : " << startPosition << " -> " << endPosition << endl;
    }

    string name() override {
        return "SNAKE";
    }
};


// Ladder class
class Ladder : public BoardEntity {
public:
    Ladder(int start, int end) : BoardEntity(start, end) {
        if (end <= start) {
            cout << "Invalid Ladder! End must be greater than start." << endl;
        }
    }

    void display() override {
        cout << "Ladder : " << startPosition << " -> " << endPosition << endl;
    }

    string name() override {
        return "LADDER";
    }
};


class BoardSetupStrategy;


// Board class
class Board {
private:
    int size;
    vector<BoardEntity*> snakesAndLadders;
    map<int, BoardEntity*> boardEntities;
public:
    Board(int s) {
        size = s * s;
    }

    bool canAddEntity(int position) {
        return boardEntities.count(position);
    }

    void addBoardEntity(BoardEntity *boardEntity) {
        snakesAndLadders.push_back(boardEntity);
        boardEntities[boardEntity->getStart()] = boardEntity;
    }

    void setupBoard(BoardSetupStrategy *strategy);

    BoardEntity* getEntity(int position) {
        if (boardEntities.count(position) == 0) return nullptr;
        return boardEntities[position];
    }

    int getBoardSize() {
        return size;
    }

    void display() {
        cout << "\n=== Board Configuration ===" << endl;
        cout << "Board size: " << getBoardSize() << " cells" << endl;

        int snakeCount = 0;
        int ladderCount = 0;
        for (auto entity : snakesAndLadders) {
            if (entity->name() == "SNAKE") snakeCount++;
            else ladderCount++;
        }

        cout << "\nSnakes: " << snakeCount << endl;
        for (auto entity : snakesAndLadders) {
            if (entity->name() == "SNAKE") 
                entity->display();
        }

        cout << "\nLadders: " << ladderCount << endl;
        for (auto entity : snakesAndLadders) {
            if (entity->name() == "LADDER") 
                entity->display();
        }

        cout << "=========================" << endl;
    }

    ~Board() {
        for (auto entity : snakesAndLadders) {
            delete entity;
        }
    }
};


// Strategy Pattern for Board Strategy 
class BoardSetupStrategy {
public:
    virtual void setupBoard(Board *board) = 0;
    virtual ~BoardSetupStrategy() {}
};


// Random Strategy with difficulty levels
class RandomBoardSetupStrategy : public BoardSetupStrategy {
public:
    enum Difficulty {
        EASY,    // More ladders, fewer snakes
        MEDIUM,  // Equal snakes and ladders
        HARD     // More snakes, fewer ladders
    };

private:
    Difficulty difficulty;

    void setupWithProbability(Board *board, double SnakeProbability) {
        int boardSize = board->getBoardSize();
        int totalEntities = boardSize / 10;        // Roughly 10% of board has entities

        for (int i = 0; i < totalEntities; i++) {
            double prob = (double)rand() / RAND_MAX;

            if (prob < SnakeProbability) {
                // Add snake
                int attempts = 0;
                while (attempts < 50) {
                    int start = rand() % (boardSize - 10) + 10;
                }
            }
        }
    }
};

// ... work in progress

