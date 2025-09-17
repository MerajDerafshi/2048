#include <iostream>
#include <cstdlib>   // For rand() and srand()
#include <ctime>     // For time()
#include <iomanip>   // For setw() to format output
#include <cctype>    // For toupper() to handle input

// Use a constant for the board size to make the code easier to modify.
const int SIZE = 4;

// --- Function Prototypes ---

// Game State Functions
void addRandomTile(int board[SIZE][SIZE]);
bool checkWin(const int board[SIZE][SIZE]);
bool checkGameOver(const int board[SIZE][SIZE]);

// Board Display
void printBoard(const int board[SIZE][SIZE]);

// Movement Functions (return true if the board changed, false otherwise)
bool moveUp(int board[SIZE][SIZE]);
bool moveDown(int board[SIZE][SIZE]);
bool moveLeft(int board[SIZE][SIZE]);
bool moveRight(int board[SIZE][SIZE]);


// --- Main Game Logic ---

int main() {
    // Initialize the game board with all zeros.
    int board[SIZE][SIZE] = {{0}};

    // Seed the random number generator.
    srand(time(0));

    // The game starts with two random tiles.
    addRandomTile(board);
    addRandomTile(board);

    // Main game loop.
    while (true) {
        printBoard(board);

        // Check for a win condition.
        if (checkWin(board)) {
            std::cout << "🎉 YOU WIN! You reached 2048! 🎉" << std::endl;
            break;
        }

        // Check for a lose condition.
        if (checkGameOver(board)) {
            std::cout << "😞 GAME OVER! No more possible moves. 😞" << std::endl;
            break;
        }
        
        std::cout << "Move (W/A/S/D) or Quit(Q): ";
        char userInput;
        std::cin >> userInput;

        bool boardChanged = false;

        // Process user input.
        switch (toupper(userInput)) {
            case 'W': // Up
                boardChanged = moveUp(board);
                break;
            case 'S': // Down
                boardChanged = moveDown(board);
                break;
            case 'A': // Left
                boardChanged = moveLeft(board);
                break;
            case 'D': // Right
                boardChanged = moveRight(board);
                break;
            case 'Q': // Quit
                std::cout << "Quitting the game. Thanks for playing!" << std::endl;
                return 0;
            default:
                std::cout << "Invalid move. Please use W, A, S, D or Q." << std::endl;
                break;
        }

        // Add a new random tile only if a valid move was made.
        if (boardChanged) {
            addRandomTile(board);
        }
    }

    return 0;
}


// --- Function Implementations ---

/**
 * @brief Prints the game board to the console with scores.
 */
void printBoard(const int board[SIZE][SIZE]) {
    int score = 0;
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            score += board[i][j];
        }
    }

    // Clear screen for a cleaner look (works on Linux/macOS)
    // On Windows, you can use system("cls")
    system("clear"); 

    std::cout << "*****************************\n";
    std::cout << "          2048 GAME\n";
    std::cout << "*****************************\n";
    std::cout << "Your Score: " << score << "\n";
    std::cout << "---------------------\n";

    for (int i = 0; i < SIZE; ++i) {
        std::cout << "|";
        for (int j = 0; j < SIZE; ++j) {
            if (board[i][j] == 0) {
                std::cout << std::setw(4) << " " << "|";
            } else {
                std::cout << std::setw(4) << board[i][j] << "|";
            }
        }
        std::cout << "\n";
    }
    std::cout << "---------------------\n";
}

/**
 * @brief Adds a new tile (either 2 or 4) to a random empty cell.
 */
void addRandomTile(int board[SIZE][SIZE]) {
    int emptyCells = 0;
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (board[i][j] == 0) {
                emptyCells++;
            }
        }
    }

    if (emptyCells == 0) return; // No space to add a tile

    // Find a random empty spot.
    int randIndex = rand() % emptyCells;
    int value = (rand() % 10 == 0) ? 4 : 2; // 10% chance of a 4, 90% chance of a 2

    int currentEmpty = 0;
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (board[i][j] == 0) {
                if (currentEmpty == randIndex) {
                    board[i][j] = value;
                    return;
                }
                currentEmpty++;
            }
        }
    }
}


/**
 * @brief Checks if the 2048 tile exists on the board.
 * @return True if 2048 is found, false otherwise.
 */
bool checkWin(const int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (board[i][j] == 2048) {
                return true;
            }
        }
    }
    return false;
}

/**
 * @brief Checks if the game is over (board is full and no moves are possible).
 * @return True if game is over, false otherwise.
 */
bool checkGameOver(const int board[SIZE][SIZE]) {
    // 1. If there's any empty cell, the game is not over.
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (board[i][j] == 0) {
                return false;
            }
        }
    }

    // 2. Board is full. Check for possible merges.
    // Check for horizontal merges
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE - 1; ++j) {
            if (board[i][j] == board[i][j + 1]) {
                return false;
            }
        }
    }

    // Check for vertical merges
    for (int j = 0; j < SIZE; ++j) {
        for (int i = 0; i < SIZE - 1; ++i) {
            if (board[i][j] == board[i + 1][j]) {
                return false;
            }
        }
    }

    // If the board is full and no merges are possible, the game is over.
    return true;
}

/**
 * @brief Performs the 'left' move.
 * @return True if the board state changed, false otherwise.
 */
bool moveLeft(int board[SIZE][SIZE]) {
    bool moved = false;
    for (int i = 0; i < SIZE; ++i) { // For each row
        // Step 1: Shift all non-zero numbers to the left
        int writeIndex = 0;
        for (int readIndex = 0; readIndex < SIZE; ++readIndex) {
            if (board[i][readIndex] != 0) {
                if (readIndex != writeIndex) {
                    board[i][writeIndex] = board[i][readIndex];
                    board[i][readIndex] = 0;
                    moved = true;
                }
                writeIndex++;
            }
        }

        // Step 2: Merge adjacent identical numbers and shift again
        for (int j = 0; j < SIZE - 1; ++j) {
            if (board[i][j] != 0 && board[i][j] == board[i][j + 1]) {
                board[i][j] *= 2;
                board[i][j + 1] = 0;
                moved = true;
                // Shift everything after the merge
                for (int k = j + 1; k < SIZE - 1; ++k) {
                    board[i][k] = board[i][k + 1];
                }
                board[i][SIZE - 1] = 0;
            }
        }
    }
    return moved;
}

/**
 * @brief Performs the 'right' move.
 * @return True if the board state changed, false otherwise.
 */
bool moveRight(int board[SIZE][SIZE]) {
    bool moved = false;
    for (int i = 0; i < SIZE; ++i) { // For each row
        // Step 1: Shift right
        int writeIndex = SIZE - 1;
        for (int readIndex = SIZE - 1; readIndex >= 0; --readIndex) {
            if (board[i][readIndex] != 0) {
                if (readIndex != writeIndex) {
                    board[i][writeIndex] = board[i][readIndex];
                    board[i][readIndex] = 0;
                    moved = true;
                }
                writeIndex--;
            }
        }

        // Step 2: Merge right
        for (int j = SIZE - 1; j > 0; --j) {
            if (board[i][j] != 0 && board[i][j] == board[i][j - 1]) {
                board[i][j] *= 2;
                board[i][j - 1] = 0;
                moved = true;
                // Shift again
                for (int k = j - 1; k > 0; --k) {
                    board[i][k] = board[i][k - 1];
                }
                board[i][0] = 0;
            }
        }
    }
    return moved;
}


/**
 * @brief Performs the 'up' move.
 * @return True if the board state changed, false otherwise.
 */
bool moveUp(int board[SIZE][SIZE]) {
    bool moved = false;
    for (int j = 0; j < SIZE; ++j) { // For each column
        // Step 1: Shift up
        int writeIndex = 0;
        for (int readIndex = 0; readIndex < SIZE; ++readIndex) {
            if (board[readIndex][j] != 0) {
                if (readIndex != writeIndex) {
                    board[writeIndex][j] = board[readIndex][j];
                    board[readIndex][j] = 0;
                    moved = true;
                }
                writeIndex++;
            }
        }

        // Step 2: Merge up
        for (int i = 0; i < SIZE - 1; ++i) {
            if (board[i][j] != 0 && board[i][j] == board[i + 1][j]) {
                board[i][j] *= 2;
                board[i + 1][j] = 0;
                moved = true;
                // Shift again
                for (int k = i + 1; k < SIZE - 1; ++k) {
                    board[k][j] = board[k + 1][j];
                }
                board[SIZE - 1][j] = 0;
            }
        }
    }
    return moved;
}

/**
 * @brief Performs the 'down' move.
 * @return True if the board state changed, false otherwise.
 */
bool moveDown(int board[SIZE][SIZE]) {
    bool moved = false;
    for (int j = 0; j < SIZE; ++j) { // For each column
        // Step 1: Shift down
        int writeIndex = SIZE - 1;
        for (int readIndex = SIZE - 1; readIndex >= 0; --readIndex) {
            if (board[readIndex][j] != 0) {
                if (readIndex != writeIndex) {
                    board[writeIndex][j] = board[readIndex][j];
                    board[readIndex][j] = 0;
                    moved = true;
                }
                writeIndex--;
            }
        }

        // Step 2: Merge down
        for (int i = SIZE - 1; i > 0; --i) {
            if (board[i][j] != 0 && board[i][j] == board[i - 1][j]) {
                board[i][j] *= 2;
                board[i - 1][j] = 0;
                moved = true;
                // Shift again
                for (int k = i - 1; k > 0; --k) {
                    board[k][j] = board[k - 1][j];
                }
                board[0][j] = 0;
            }
        }
    }
    return moved;
}