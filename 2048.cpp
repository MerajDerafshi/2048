#include <bits/stdc++.h>
#ifdef _WIN32
#include <windows.h>
#endif
#include <fstream>
#include <ctime>
#include <conio.h>
#include <chrono>
#include <thread>
#include <iomanip> 

#define PURPLE "\033[35m"
#define AMETHYSTINE "\033[1;35m"
#define TURQUOISE "\033[1;36m"
#define COBALTBLUE "\033[36m"
#define GRAY "\033[1;90m"
#define RED "\033[1;31m"
#define BLUE "\033[1;34m"
#define YELLOW "\033[1;33m"
#define GREEN "\033[1;92m"
#define SILVER "\033[1;97m"
#define BRONZE "\033[0;33m"
#define RESET "\033[0m"


using namespace std;
using namespace chrono;

const int BOARD_SIZE = 4; // Renamed from SIZE to BOARD_SIZE to avoid conflict

void addRandomTile(int board[BOARD_SIZE][BOARD_SIZE]);
bool checkWin(const int board[BOARD_SIZE][BOARD_SIZE]);
bool checkGameOver(const int board[BOARD_SIZE][BOARD_SIZE]);
void printBoard(const int board[BOARD_SIZE][BOARD_SIZE]);
bool moveUp(int board[BOARD_SIZE][BOARD_SIZE]);
bool moveDown(int board[BOARD_SIZE][BOARD_SIZE]);
bool moveLeft(int board[BOARD_SIZE][BOARD_SIZE]);
bool moveRight(int board[BOARD_SIZE][BOARD_SIZE]);
void mainGame();
void leaderboard();
int showMenu();

// Utility
void clearScreen();
void pauseForMilliseconds(int seconds);

void gotoxy(int x, int y);
void showConsoleCursor(bool showFlag);

// Moves the console cursor to a specified position (Windows only).
void gotoxy(int x, int y) {
    COORD coord = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

// Hides or shows the console cursor (Windows only).
void showConsoleCursor(bool showFlag) {
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(out, &cursorInfo);
    cursorInfo.bVisible = showFlag;
    SetConsoleCursorInfo(out, &cursorInfo);
}

int main() {
    #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    #endif

    while (true) {
        int choice = showMenu(); // New menu returns 0 for New Game, 1 for LB, 2 for Exit

        switch (choice) {
        case 0: 
            mainGame();
            break; // Added break to prevent falling through to leaderboard
        case 1: // Leaderboard
            leaderboard(); // This will load, sort, and display the leaderboard
            cout  << "\033[1;37m" << "\nPress Enter to return to the menu..." << RESET;
            getch();
            break;
        case 2: // Exit
            cout << RED << "Exiting game. Goodbye!\n" << RESET;
            pauseForMilliseconds(2000);
            return 0; // Exit the program
        }
    }

    return 0;
}

void clearScreen() {
    // Clears the console screen.
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pauseForMilliseconds(int milliseconds) {
    // Pauses the program execution for a specified duration.
    this_thread::sleep_for(chrono::milliseconds(milliseconds));
}

// Dummy function for leaderboard to allow compilation
void leaderboard() {
    clearScreen();
    cout << YELLOW << "Leaderboard is not yet implemented.\n" << RESET;
}


void mainGame() {
    int board[BOARD_SIZE][BOARD_SIZE] = {{0}};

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
        char userInput = getch(); // Use getch() for immediate input without Enter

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
                return ;
            default:
                // No need for an output on invalid move, the loop will just restart
                break;
        }

        if (boardChanged) {
            addRandomTile(board);
        }
    } 
    cout << "\nPress Enter to return to the menu..." << RESET;
    getch();
}

int showMenu() {
    #ifdef _WIN32
    showConsoleCursor(false); // Hide the cursor for a clean look
    #endif
    clearScreen();
    // Print animated title
    cout << string(17, ' ') << RED << " ___     ___   " << RESET << COBALTBLUE << " _  _      ___  \n" << RESET;
    pauseForMilliseconds(250);
    cout << string(17, ' ') << RED << "|__ \\   / _ \\  "             << RESET << COBALTBLUE << "| || |    / _ \\ \n"        << RESET;
    pauseForMilliseconds(250);
    cout << string(17, ' ') << RED << "   ) | | | | | " << RESET << COBALTBLUE << "| || |_  | (_) |\n" << RESET;
    pauseForMilliseconds(250);
    cout << string(17, ' ') << RED << "  / /  | | | | "    << RESET << COBALTBLUE << "|__   _|  > _ < \n"     << RESET;
    pauseForMilliseconds(250);
    cout << string(17, ' ') << RED << " / /_  | |_| | "   << RESET << COBALTBLUE << "   | |   | (_) |\n" << RESET;
    pauseForMilliseconds(250);
    cout << string(17, ' ') << RED << "|____|  \\___/  " << RESET << COBALTBLUE << "   |_|    \\___/ \n" << RESET;
    pauseForMilliseconds(1000);

    string menuItems[] = { "        New Game        ", "       Leaderboard      ", "          Exit          " };
    int selectedOption = 0;
    char key;

    while (true) {
        for (int i = 0; i < 3; i++) {
            int y_pos = 7 + i * 3;
            string textColor = (i == selectedOption) ? RED : TURQUOISE;

            #ifdef _WIN32
            gotoxy(20, y_pos);
            #endif
            cout << COBALTBLUE << "┌────────────────────────┐";

            #ifdef _WIN32
            gotoxy(20, y_pos + 1);
            #endif
            cout << COBALTBLUE << "│" << textColor << menuItems[i] << RESET << COBALTBLUE << "│";

            #ifdef _WIN32
            gotoxy(20, y_pos + 2);
            #endif
            cout << COBALTBLUE << "└────────────────────────┘" << RESET;
        }
        
        key = getch();
        switch (key) {
            case 'w':
            case 72: // Up arrow key code
                selectedOption = (selectedOption > 0) ? selectedOption - 1 : 2;
                break;
            case 's':
            case 80: // Down arrow key code
                selectedOption = (selectedOption < 2) ? selectedOption + 1 : 0;
                break;
            case 13: // Enter key
                #ifdef _WIN32
                showConsoleCursor(true); // Show the cursor again before proceeding
                #endif
                return selectedOption;
        }
    }
}

void printBoard(const int board[BOARD_SIZE][BOARD_SIZE]) {
    int score = 0;
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            score += board[i][j];
        }
    }

    clearScreen(); 

    cout << "*****************************\n";
    cout << "          2048 GAME\n";
    cout << "*****************************\n";
    cout << "Your Score: " << score << "\n";
    cout << "---------------------\n";

    for (int i = 0; i < BOARD_SIZE; ++i) {
        cout << "|";
        for (int j = 0; j < BOARD_SIZE; ++j) {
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

void addRandomTile(int board[BOARD_SIZE][BOARD_SIZE]) {
    vector<pair<int, int>> emptyCells;
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            if (board[i][j] == 0) {
                emptyCells.push_back({i, j});
            }
        }
    }

    if (emptyCells.empty()) return;

    int randIndex = rand() % emptyCells.size();
    int value = (rand() % 10 == 0) ? 4 : 2; // 10% chance for a 4

    board[emptyCells[randIndex].first][emptyCells[randIndex].second] = value;
}

bool checkWin(const int board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            if (board[i][j] == 2048) {
                return true;
            }
        }
    }
    return false;
}

bool checkGameOver(const int board[BOARD_SIZE][BOARD_SIZE]) {
    // Check for empty cells
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            if (board[i][j] == 0) {
                return false;
            }
        }
    }

    // Check for possible merges (horizontally and vertically)
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            if (i < BOARD_SIZE - 1 && board[i][j] == board[i + 1][j]) {
                return false;
            }
            if (j < BOARD_SIZE - 1 && board[i][j] == board[i][j + 1]) {
                return false;
            }
        }
    }

    return true;
}

bool moveLeft(int board[BOARD_SIZE][BOARD_SIZE]) {
    bool moved = false;
    for (int i = 0; i < BOARD_SIZE; ++i) {
        // Step 1: Shift non-zero numbers to the left
        int writeIndex = 0;
        for (int readIndex = 0; readIndex < BOARD_SIZE; ++readIndex) {
            if (board[i][readIndex] != 0) {
                if (readIndex != writeIndex) {
                    board[i][writeIndex] = board[i][readIndex];
                    board[i][readIndex] = 0;
                    moved = true;
                }
                writeIndex++;
            }
        }

        // Step 2: Merge adjacent identical numbers
        for (int j = 0; j < BOARD_SIZE - 1; ++j) {
            if (board[i][j] != 0 && board[i][j] == board[i][j + 1]) {
                board[i][j] *= 2;
                moved = true;
                // Shift everything after the merge
                for (int k = j + 1; k < BOARD_SIZE - 1; ++k) {
                    board[i][k] = board[i][k + 1];
                }
                board[i][BOARD_SIZE - 1] = 0;
            }
        }
    }
    return moved;
}

bool moveRight(int board[BOARD_SIZE][BOARD_SIZE]) {
    bool moved = false;
    for (int i = 0; i < BOARD_SIZE; ++i) {
        // Step 1: Shift right
        int writeIndex = BOARD_SIZE - 1;
        for (int readIndex = BOARD_SIZE - 1; readIndex >= 0; --readIndex) {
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
        for (int j = BOARD_SIZE - 1; j > 0; --j) {
            if (board[i][j] != 0 && board[i][j] == board[i][j - 1]) {
                board[i][j] *= 2;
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

bool moveUp(int board[BOARD_SIZE][BOARD_SIZE]) {
    bool moved = false;
    for (int j = 0; j < BOARD_SIZE; ++j) { // For each column
        // Step 1: Shift up
        int writeIndex = 0;
        for (int readIndex = 0; readIndex < BOARD_SIZE; ++readIndex) {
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
        for (int i = 0; i < BOARD_SIZE - 1; ++i) {
            if (board[i][j] != 0 && board[i][j] == board[i + 1][j]) {
                board[i][j] *= 2;
                moved = true;
                // Shift again
                for (int k = i + 1; k < BOARD_SIZE - 1; ++k) {
                    board[k][j] = board[k + 1][j];
                }
                board[BOARD_SIZE - 1][j] = 0;
            }
        }
    }
    return moved;
}

bool moveDown(int board[BOARD_SIZE][BOARD_SIZE]) {
    bool moved = false;
    for (int j = 0; j < BOARD_SIZE; ++j) { // For each column
        // Step 1: Shift down
        int writeIndex = BOARD_SIZE - 1;
        for (int readIndex = BOARD_SIZE - 1; readIndex >= 0; --readIndex) {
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
        for (int i = BOARD_SIZE - 1; i > 0; --i) {
            if (board[i][j] != 0 && board[i][j] == board[i - 1][j]) {
                board[i][j] *= 2;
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