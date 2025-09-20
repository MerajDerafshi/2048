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

#define PURPLE      "\033[35m"
#define AMETHYSTINE "\033[1;35m"
#define TURQUOISE   "\033[1;36m"
#define COBALTBLUE  "\033[36m"
#define GRAY        "\033[1;90m"
#define RED         "\033[1;31m"
#define BLUE        "\033[1;34m"
#define YELLOW      "\033[1;33m"
#define GREEN       "\033[1;92m"
#define SILVER      "\033[1;97m"
#define BRONZE      "\033[0;33m"
#define RESET       "\033[0m"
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

// Structure to hold player data for the leaderboard
struct Player {
    string name;
    int score = 0;
    string gameResult;
};

// --- Global Variables ---
string playerName;
Player players[100];
int NumOfPlayers = 0;


// --- Function Prototypes ---
// Utility
void clearScreen();
void pauseForMilliseconds(int seconds);

// Cursor
void gotoxy(int x, int y);
void showConsoleCursor(bool showFlag);

// Menu and Game Flow
int showMenu();
void getPlayerName();
void mainGame();

// Leaderboard
void leaderboard();
void sortLeaderboard();
void loadData();
void saveData(string name, int score, string result);
void saveInfo();

// Game Logic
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

void getPlayerName() {
    clearScreen();
    cout << "\033[1;37;46m" << "\nEnter your name:\n" << RESET;
    cin >> playerName;
}


// --- Utility and Core Functions ---

void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pauseForMilliseconds(int milliseconds) {
    this_thread::sleep_for(chrono::milliseconds(milliseconds));
}

void gotoxy(int x, int y) {
    #ifdef _WIN32
    COORD coord = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
    #endif
}

void showConsoleCursor(bool showFlag) {
    #ifdef _WIN32
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(out, &cursorInfo);
    cursorInfo.bVisible = showFlag;
    SetConsoleCursorInfo(out, &cursorInfo);
    #endif
}

int showMenu() {
    showConsoleCursor(false);
    clearScreen();
    // Print animated title
    cout << string(17, ' ') << PURPLE << " ___   "  << RESET << YELLOW << "  ___   "  << RESET << PURPLE << " _  _   "  << RESET << YELLOW << "   ___  \n"  << RESET;
    pauseForMilliseconds(250);
    cout << string(17, ' ') << PURPLE << "|__ \\  " << RESET << YELLOW << " / _ \\  " << RESET << PURPLE << "| || |  "  << RESET << YELLOW << "  / _ \\ \n" << RESET;
    pauseForMilliseconds(250);
    cout << string(17, ' ') << PURPLE << "   ) | "  << RESET << YELLOW << "| | | | "  << RESET << PURPLE << "| || |_ "  << RESET << YELLOW << " | (_) |\n"  << RESET;
    pauseForMilliseconds(250);
    cout << string(17, ' ') << PURPLE << "  / /  "  << RESET << YELLOW << "| | | | "  << RESET << PURPLE << "|__   _| " << RESET << YELLOW << " > _ < \n"   << RESET;
    pauseForMilliseconds(250);
    cout << string(17, ' ') << PURPLE << " / /_  "  << RESET << YELLOW << "| |_| | "  << RESET << PURPLE << "   | |  "  << RESET << YELLOW << " | (_) |\n"  << RESET;
    pauseForMilliseconds(250);
    cout << string(17, ' ') << PURPLE << "|____| "  << RESET << YELLOW << " \\___/  " << RESET << PURPLE << "   |_|  "  << RESET << YELLOW << "  \\___/ \n" << RESET;
    pauseForMilliseconds(1000);

    string menuItems[] = { "        New Game        ", "       Leaderboard      ", "          Exit          " };
    int selectedOption = 0;
    char key;

    while (true) {
        for (int i = 0; i < 3; i++) {
            int y_pos = 7 + i * 3;
            string textColor = (i == selectedOption) ? TURQUOISE : YELLOW;

            gotoxy(20, y_pos);
            cout << PURPLE << "┌────────────────────────┐";
            gotoxy(20, y_pos + 1);
            cout << PURPLE << "│" << RESET << textColor << menuItems[i] << RESET << PURPLE << "│";
            gotoxy(20, y_pos + 2);
            cout << PURPLE << "└────────────────────────┘" << RESET;
        }
        
        key = getch();
        switch (toupper(key)) {
            case 'W':
            case 72: // Up arrow
                selectedOption = (selectedOption > 0) ? selectedOption - 1 : 2;
                break;
            case 'S':
            case 80: // Down arrow
                selectedOption = (selectedOption < 2) ? selectedOption + 1 : 0;
                break;
            case 13: // Enter
                showConsoleCursor(true);
                return selectedOption;
        }
    }
}

void mainGame() {
    getPlayerName();
    int board[BOARD_SIZE][BOARD_SIZE] = {{0}};
    int score = 0;

    srand(time(0));
    addRandomTile(board);
    addRandomTile(board);

    while (true) {
        printBoard(board, score);

        if (checkWin(board)) {
            cout << GREEN << "Congratulations, you win! You reached 2048!\n" << RESET;
            saveData(playerName, score, "Won");
            break;
        }
        if (checkGameOver(board)) {
            cout << RED << "GAME OVER! No more possible moves.\n" << RESET;
            saveData(playerName, score, "Lost");
            break;
        }
        
        cout << "Move (W/A/S/D) or arrow keys\n";
        cout << "ESC -> Quit\n";

        char userInput = getch();
        bool boardChanged = false;

        switch (toupper(userInput)) {
            case 'W': 
            case 72:
                boardChanged = moveUp(board, score);
                break;
            case 'S': 
            case 80:
                boardChanged = moveDown(board, score);
                break;
            case 'A': 
            case 75:
                boardChanged = moveLeft(board, score);
                break;
            case 'D': 
            case 77:
                boardChanged = moveRight(board, score);
                break;
            case 27: // ESC
                cout << BRONZE << "Quitting the game. Thanks for playing!\n" << RESET;
                saveData(playerName, score, "Quit");
                pauseForMilliseconds(2000);
                return;
            default:
                break;
        }

        if (boardChanged) {
            addRandomTile(board);
        }
    } 
    cout << "\nPress Enter to return to the menu..." << RESET;
    getch();
}


// --- Leaderboard Functions ---

void saveData(string name, int score, string result) {
    loadData();

    bool playerFound = false;
    // Check if the player already exists on the leaderboard
    for (int i = 0; i < NumOfPlayers; i++) {
        if (players[i].name == name) {
            playerFound = true;
            // Update the record only if the new score is higher
            if (score > players[i].score) {
                players[i].score = score;
                players[i].gameResult = result;
            }
            break;
        }
    }

    // If the player is new and there's space, add them
    if (!playerFound && NumOfPlayers < 100) {
        players[NumOfPlayers].name = name;
        players[NumOfPlayers].score = score;
        players[NumOfPlayers].gameResult = result;
        NumOfPlayers++;
    }

    saveInfo(); // Save the updated data
}
 
void loadData() {
    ifstream file("2048_leaderboard.txt");
    if (file.is_open()) {
        NumOfPlayers = 0;
        while (NumOfPlayers < 100 && file >> players[NumOfPlayers].name >> players[NumOfPlayers].score >> players[NumOfPlayers].gameResult) {
            NumOfPlayers++;
        }
    }
    file.close();
}

void sortLeaderboard() {
    // Sorts players with a two-tiered priority: Game Result, then Score.
    for (int i = 0; i < NumOfPlayers - 1; i++) {
        for (int j = i + 1; j < NumOfPlayers; j++) {
            bool shouldSwap = false;

            // Priority 1: Game Result (Winners come first)
            // If player j won and player i did not, player j is "greater" and should come first.
            if (players[j].gameResult == "Won" && players[i].gameResult != "Won") {
                shouldSwap = true;
            } 
            // Priority 2: Score (within the same result tier)
            // This checks if both players are winners OR both are non-winners.
            else if ((players[j].gameResult == "Won") == (players[i].gameResult == "Won")) {
                if (players[j].score > players[i].score) {
                    shouldSwap = true;
                }
            }

            if (shouldSwap) {
                Player temp = players[i];
                players[i] = players[j];
                players[j] = temp;
            }
        }
    }
}

void saveInfo() {
    ofstream file("2048_leaderboard.txt", ios::trunc);
    if (file.is_open()) {
        for (int i = 0; i < NumOfPlayers; i++) {
            file << players[i].name << " " << players[i].score << " " << players[i].gameResult << "\n";
        }
    }
    file.close();
}

void leaderboard() {

    clearScreen();
    loadData();
    sortLeaderboard();
    
    cout << TURQUOISE   << " _                _           _                         _ \n";
    cout <<                "| | ___  __ _  __| | ___ _ __| |__   ___   __ _ _ __ __| |\n";
    cout <<                "| |/ _ \\/ _` |/ _` |/ _ \\ '__| '_ \\ / _ \\ / _` | '__/ _` |\n" << RESET;
    cout << AMETHYSTINE << "| |  __/ (_| | (_| |  __/ |  | |_) | (_) | (_| | | | (_| |\n";
    cout <<                "|_|\\___|\\__,_|\\__,_|\\___|_|  |_.__/ \\___/ \\__,_|_|  \\__,_|\n" << "\n" << RESET;
    pauseForMilliseconds(1000);
    
    cout << SILVER << setw(20) << left << "Name"
         << setw(15) << "Result"
         << setw(10) << "Score" << RESET << "\n";
    cout << PURPLE << string(45, '_') << RESET << "\n";

    // Print each player's data
    for (int i = 0; i < NumOfPlayers; i++) {
        string color;
        if (i == 0)      color = YELLOW; 
        else if (i == 1) color = GRAY;   
        else if (i == 2) color = BRONZE; 
        else             color = RESET;  

        cout << color << setw(20) << left << players[i].name
             << setw(15) << players[i].gameResult
             << setw(10) << players[i].score << RESET << "\n";
    }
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
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            if (board[i][j] == 0) return false;
            if (i < BOARD_SIZE - 1 && board[i][j] == board[i + 1][j]) return false;
            if (j < BOARD_SIZE - 1 && board[i][j] == board[i][j + 1]) return false;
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

    cout << TURQUOISE << "┌───────────────────────────────┐\n" << RESET;
    cout << TURQUOISE << "│" << RESET << YELLOW << " ___     ___    _  _      ___  "    << RESET << TURQUOISE << "│\n" << RESET;
    cout << TURQUOISE << "│" << RESET << YELLOW << "|__ \\   / _ \\  | || |    / _ \\ " << RESET << TURQUOISE << "│\n" << RESET;
    cout << TURQUOISE << "│" << RESET << YELLOW << "   ) | | | | | | || |_  | (_) |"    << RESET << TURQUOISE << "│\n" << RESET;
    cout << TURQUOISE << "│" << RESET << YELLOW << "  / /  | | | | |__   _|  > _ < "    << RESET << TURQUOISE << "│\n" << RESET;
    cout << TURQUOISE << "│" << RESET << YELLOW << " / /_  | |_| |    | |   | (_) |"    << RESET << TURQUOISE << "│\n" << RESET;
    cout << TURQUOISE << "│" << RESET << YELLOW << "|____|  \\___/     |_|    \\___/ "  << RESET << TURQUOISE << "│\n" << RESET;
    cout << TURQUOISE << "├───────────────────────────────┤\n" << RESET;
    cout << TURQUOISE << "│" << RESET << "Your Score: " << GREEN << setw(19) << score   << RESET << TURQUOISE << "│\n" << RESET;
    cout << TURQUOISE << "├───────┰───────┰───────┰───────┤\n" << RESET;

    for (int i = 0; i < BOARD_SIZE; ++i) {
        cout << TURQUOISE << "│" << RESET;
        for (int j = 0; j < BOARD_SIZE; ++j) {
            string color = RESET;
            switch(board[i][j]) {
                case 2:
                    color = COLOR_2; 
                    break;
                case 4: 
                    color = COLOR_4; 
                    break;
                case 8:
                    color = COLOR_8; 
                    break;
                case 16: 
                    color = COLOR_16; 
                    break;
                case 32: 
                    color = COLOR_32; 
                    break;
                case 64: 
                    color = COLOR_64; 
                    break;
                case 128: 
                    color = COLOR_128; 
                    break;
                case 256: 
                    color = COLOR_256; 
                    break;
                case 512: 
                    color = COLOR_512; 
                    break;
                case 1024: 
                    color = COLOR_1024; 
                    break;
                case 2048: 
                    color = COLOR_2048; 
                    break;
            }
            if (board[i][j] == 0) {
                cout << setw(7) << " ";
            } else {
                cout << color << setw(7) << board[i][j] << RESET;
            }
            cout << TURQUOISE << "│" << RESET;
        }
        cout << "\n";
    }
    cout << TURQUOISE << "└───────┸───────┸───────┸───────┘\n" << RESET;
}

bool moveLeft(int board[BOARD_SIZE][BOARD_SIZE], int& score) {
    bool moved = false;
    for (int i = 0; i < BOARD_SIZE; ++i) {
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

        for (int j = 0; j < BOARD_SIZE - 1; ++j) {
            if (board[i][j] != 0 && board[i][j] == board[i][j + 1]) {
                board[i][j] *= 2;
                score += board[i][j];
                moved = true;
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

        for (int j = BOARD_SIZE - 1; j > 0; --j) {
            if (board[i][j] != 0 && board[i][j] == board[i][j - 1]) {
                board[i][j] *= 2;
                score += board[i][j];
                moved = true;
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
    for (int j = 0; j < BOARD_SIZE; ++j) {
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

        for (int i = 0; i < BOARD_SIZE - 1; ++i) {
            if (board[i][j] != 0 && board[i][j] == board[i + 1][j]) {
                board[i][j] *= 2;
                score += board[i][j];
                moved = true;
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
    for (int j = 0; j < BOARD_SIZE; ++j) {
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

        for (int i = BOARD_SIZE - 1; i > 0; --i) {
            if (board[i][j] != 0 && board[i][j] == board[i - 1][j]) {
                board[i][j] *= 2;
                score += board[i][j];
                moved = true;
                for (int k = i - 1; k > 0; --k) {
                    board[k][j] = board[k - 1][j];
                }
                board[0][j] = 0;
            }
        }
    }
    return moved;
}