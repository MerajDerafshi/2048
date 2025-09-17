#include <bits/stdc++.h>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <cctype>
using namespace std;

const int SIZE = 4;

void addRandomTile(int board[SIZE][SIZE]);
bool checkWin(const int board[SIZE][SIZE]);
bool checkGameOver(const int board[SIZE][SIZE]);
void printBoard(const int board[SIZE][SIZE]);
bool moveUp(int board[SIZE][SIZE]);
bool moveDown(int board[SIZE][SIZE]);
bool moveLeft(int board[SIZE][SIZE]);
bool moveRight(int board[SIZE][SIZE]);

int main() {
    int board[SIZE][SIZE] = {{0}};

    srand(time(0));

    addRandomTile(board);
    addRandomTile(board);

    while (true) {
        printBoard(board);

        if (checkWin(board)) {
            cout << "🎉 YOU WIN! You reached 2048! 🎉" << "\n";
            break;
        }
        if (checkGameOver(board)) {
            cout << "😞 GAME OVER! No more possible moves. 😞" << "\n";
            break;
        }
        
        cout << "Move (W/A/S/D) or Quit(Q): ";
        char userInput;
        cin >> userInput;

        bool boardChanged = false;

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
                cout << "Quitting the game. Thanks for playing!" << '\n';
                return 0;
            default:
                cout << "Invalid move. Please use W, A, S, D or Q." << "\n";
                break;
        }

        if (boardChanged) {
            addRandomTile(board);
        }
    }

    return 0;
}


void printBoard(const int board[SIZE][SIZE]) {
    int score = 0;
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            score += board[i][j];
        }
    }

    // Clear screen for a cleaner look (on Linux/macOS, you can use system("cls"))
    system("cls"); 

    cout << "*****************************\n";
    cout << "          2048 GAME\n";
    cout << "*****************************\n";
    cout << "Your Score: " << score << "\n";
    cout << "---------------------\n";

    for (int i = 0; i < SIZE; ++i) {
        cout << "|";
        for (int j = 0; j < SIZE; ++j) {
            if (board[i][j] == 0) {
                cout << setw(4) << " " << "|";
            } else {
                cout << setw(4) << board[i][j] << "|";
            }
        }
        cout << "\n";
    }
    cout << "---------------------\n";
}

void addRandomTile(int board[SIZE][SIZE]) {
    int emptyCells = 0;
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (board[i][j] == 0) {
                emptyCells++;
            }
        }
    }

    if (emptyCells == 0) return;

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


bool moveLeft(int board[SIZE][SIZE]) {
    bool moved = false;
    for (int i = 0; i < SIZE; ++i) {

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


bool moveRight(int board[SIZE][SIZE]) {
    bool moved = false;
    for (int i = 0; i < SIZE; ++i) {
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