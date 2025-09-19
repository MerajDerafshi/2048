#include <bits/stdc++.h>
#include <fstream>
#include <ctime>
#include <conio.h>
#include <chrono>
#include <thread>
#include <iomanip> 

#ifdef _WIN32
#include <windows.h>
#endif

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
// Tile Number Colors
#define COLOR_2     "\033[38;5;250m"
#define COLOR_4     "\033[38;5;228m"
#define COLOR_8     "\033[38;5;208m"
#define COLOR_16    "\033[38;5;196m"
#define COLOR_32    "\033[38;5;117m"
#define COLOR_64    "\033[38;5;33m"
#define COLOR_128   "\033[38;5;201m"
#define COLOR_256   "\033[38;5;129m"
#define COLOR_512   "\033[38;5;118m"
#define COLOR_1024  "\033[0;33m"
#define COLOR_2048  "\033[35m"


using namespace std;
using namespace chrono;

const int BOARD_SIZE = 4;

// Utility
void clearScreen();
void pauseForMilliseconds(int seconds);

// Cursor
void gotoxy(int x, int y);
void showConsoleCursor(bool showFlag);

int showMenu();
void mainGame();
void leaderboard();

bool checkWin(const int board[BOARD_SIZE][BOARD_SIZE]);
bool checkGameOver(const int board[BOARD_SIZE][BOARD_SIZE]);

void addRandomTile(int board[BOARD_SIZE][BOARD_SIZE]);
void printBoard(const int board[BOARD_SIZE][BOARD_SIZE], int score);

bool moveUp(int board[BOARD_SIZE][BOARD_SIZE], int& score);
bool moveDown(int board[BOARD_SIZE][BOARD_SIZE], int& score);
bool moveLeft(int board[BOARD_SIZE][BOARD_SIZE], int& score);
bool moveRight(int board[BOARD_SIZE][BOARD_SIZE], int& score);


int main() {
    #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    #endif

    while (true) {
        int choice = showMenu();

        switch (choice) {
        case 0:

            mainGame();
            break;

        case 1:

            leaderboard();
            cout  << "\033[1;37m" << "\nPress Enter to return to the menu..." << RESET;
            getch();
            break;

        case 2:

            cout << RED << "\nExiting game. Goodbye!\n" << RESET;
            pauseForMilliseconds(2000);
            return 0;

        }
    }

    return 0;
}

void clearScreen() {
    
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

void mainGame() {
    int board[BOARD_SIZE][BOARD_SIZE] = {{0}};
    int score = 0;

    srand(time(0));

    addRandomTile(board);
    addRandomTile(board);

    while (true) {
        printBoard(board, score);

        if (checkWin(board)) {
            cout << "YOU WIN! You reached 2048!" << "\n";
            break;
        }
        if (checkGameOver(board)) {
            cout << "GAME OVER! No more possible moves." << "\n";
            break;
        }
        
        cout << "Move (W/A/S/D) or arrow keys\n";
        cout << "ESC -> Quit\n";

        char userInput = getch();

        bool boardChanged = false;

        switch (toupper(userInput)) {
            case 'W': // Up
            case 72 : // Up arrow key code
                boardChanged = moveUp(board, score);
                break;
            case 'S': // Down
            case 80 : // Down arrow key code
                boardChanged = moveDown(board, score);
                break;
            case 'A': // Left
            case 75 : // Left arrow key code
                boardChanged = moveLeft(board, score);
                break;
            case 'D': // Right
            case 77 : // Right arrow key code
                boardChanged = moveRight(board, score);
                break;
            case 27: // ESC
                cout << "Quitting the game. Thanks for playing!" << '\n';
                pauseForMilliseconds(2000);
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

// Dummy function for leaderboard to allow compilation
void leaderboard() {
    clearScreen();
    cout << YELLOW << "Leaderboard is not yet implemented.\n" << RESET;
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


void addRandomTile(int board[BOARD_SIZE][BOARD_SIZE]) {
    int emptyCount = 0;
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            if (board[i][j] == 0) {
                emptyCount++;
            }
        }
    }

    if (emptyCount == 0) return;
    int targetIndex = rand() % emptyCount;
    int value = (rand() % 10 == 0) ? 4 : 2;

    int currentIndex = 0;
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            if (board[i][j] == 0) {
                if (currentIndex == targetIndex) {
                    board[i][j] = value;
                    return;
                }
                currentIndex++;
            }
        }
    }
}


void printBoard(const int board[BOARD_SIZE][BOARD_SIZE], int score) {
    clearScreen(); 

    cout << TURQUOISE << "┌───────────────────────────────┐\n"                                                         << RESET;
    cout << TURQUOISE << "│" << RESET << YELLOW << " ___     ___    _  _      ___  "    << RESET << TURQUOISE << "│\n" << RESET;
    cout << TURQUOISE << "│" << RESET << YELLOW << "|__ \\   / _ \\  | || |    / _ \\ " << RESET << TURQUOISE << "│\n" << RESET;
    cout << TURQUOISE << "│" << RESET << YELLOW << "   ) | | | | | | || |_  | (_) |"    << RESET << TURQUOISE << "│\n" << RESET;
    cout << TURQUOISE << "│" << RESET << YELLOW << "  / /  | | | | |__   _|  > _ < "    << RESET << TURQUOISE << "│\n" << RESET;
    cout << TURQUOISE << "│" << RESET << YELLOW << " / /_  | |_| |    | |   | (_) |"    << RESET << TURQUOISE << "│\n" << RESET;
    cout << TURQUOISE << "│" << RESET << YELLOW << "|____|  \\___/     |_|    \\___/ "  << RESET << TURQUOISE << "│\n" << RESET;
    cout << TURQUOISE << "├───────────────────────────────┤\n"                                                         << RESET;
    cout << TURQUOISE << "│" << RESET << "Your Score: " << GREEN << setw(19) << score   << RESET << TURQUOISE << "│\n" << RESET;
    cout << TURQUOISE << "├───────┰───────┰───────┰───────┤\n"                                                         << RESET;

    for (int i = 0; i < BOARD_SIZE; ++i) {
        cout << TURQUOISE << "│" << RESET;
        for (int j = 0; j < BOARD_SIZE; ++j) {
            switch (board[i][j])
            {
            case 0:
                cout               << setw(7) << " "         << TURQUOISE << "│" << RESET;
                break;
            case 2:
                cout << COLOR_2    << setw(7) << board[i][j] << TURQUOISE << "│" << RESET;
                break;
            case 4:
                cout << COLOR_4    << setw(7) << board[i][j] << TURQUOISE << "│" << RESET;
                break;
            case 8:
                cout << COLOR_8    << setw(7) << board[i][j] << TURQUOISE << "│" << RESET;
                break;
            case 16:
                cout << COLOR_16   << setw(7) << board[i][j] << TURQUOISE << "│" << RESET;
                break;
            case 32:
                cout << COLOR_32   << setw(7) << board[i][j] << TURQUOISE << "│" << RESET;
                break;
            case 64:
                cout << COLOR_64   << setw(7) << board[i][j] << TURQUOISE << "│" << RESET;
                break;
            case 128:
                cout << COLOR_128  << setw(7) << board[i][j] << TURQUOISE << "│" << RESET;
                break;
            case 256:
                cout << COLOR_256  << setw(7) << board[i][j] << TURQUOISE << "│" << RESET;
                break;
            case 512:
                cout << COLOR_512  << setw(7) << board[i][j] << TURQUOISE << "│" << RESET;
                break;
            case 1024:
                cout << COLOR_1024 << setw(7) << board[i][j] << TURQUOISE << "│" << RESET;
                break;
            case 2048:
                cout << COLOR_2048 << setw(7) << board[i][j] << TURQUOISE << "│" << RESET;
                break;
            
            default:
                break;
            }
        }
        cout << "\n";
    }
    cout << TURQUOISE << "└───────┸───────┸───────┸───────┘\n" << RESET;
}

bool moveLeft(int board[BOARD_SIZE][BOARD_SIZE], int& score) {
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
                score += board[i][j];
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

bool moveRight(int board[BOARD_SIZE][BOARD_SIZE], int& score) {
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
                score += board[i][j];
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

bool moveUp(int board[BOARD_SIZE][BOARD_SIZE], int& score) {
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
                score += board[i][j];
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

bool moveDown(int board[BOARD_SIZE][BOARD_SIZE], int& score) {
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
                score += board[i][j];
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