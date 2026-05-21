#include <iostream>
#include <array>
#include <limits>

using namespace std;

// ─────────────────────────────────────────
//  Board
// ─────────────────────────────────────────
array<char, 9> board;

void initBoard() {
    for (int i = 0; i < 9; ++i)
        board[i] = '1' + i;   // slots labeled 1-9
}

void displayBoard() {
    cout << "\n";
    cout << "  " << board[0] << " | " << board[1] << " | " << board[2] << "\n";
    cout << " ---+---+---\n";
    cout << "  " << board[3] << " | " << board[4] << " | " << board[5] << "\n";
    cout << " ---+---+---\n";
    cout << "  " << board[6] << " | " << board[7] << " | " << board[8] << "\n";
    cout << "\n";
}

// ─────────────────────────────────────────
//  Win / Draw detection
// ─────────────────────────────────────────
const int WIN_LINES[8][3] = {
    {0,1,2}, {3,4,5}, {6,7,8},   // rows
    {0,3,6}, {1,4,7}, {2,5,8},   // columns
    {0,4,8}, {2,4,6}             // diagonals
};

bool checkWin(char mark) {
    for (auto& line : WIN_LINES)
        if (board[line[0]] == mark &&
            board[line[1]] == mark &&
            board[line[2]] == mark)
            return true;
    return false;
}

bool checkDraw() {
    for (char c : board)
        if (c != 'X' && c != 'O') return false;
    return true;
}

// ─────────────────────────────────────────
//  Player move
// ─────────────────────────────────────────
void playerMove(char mark, const string& name) {
    int choice;
    while (true) {
        cout << name << " (" << mark << "), enter position (1-9): ";
        cin >> choice;

        // Input validation
        if (cin.fail() || choice < 1 || choice > 9) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "  Invalid input. Try again.\n";
            continue;
        }

        int idx = choice - 1;
        if (board[idx] == 'X' || board[idx] == 'O') {
            cout << "  Cell already taken. Choose another.\n";
            continue;
        }

        board[idx] = mark;
        break;
    }
}

// ─────────────────────────────────────────
//  Single game
// ─────────────────────────────────────────
void playGame(const string& p1, const string& p2) {
    initBoard();

    string players[2] = {p1, p2};
    char   marks[2]   = {'X', 'O'};
    int    turn       = 0;

    cout << "\n============================\n";
    cout << "  New Game: " << p1 << " vs " << p2 << "\n";
    cout << "============================\n";
    displayBoard();

    while (true) {
        playerMove(marks[turn], players[turn]);
        displayBoard();

        if (checkWin(marks[turn])) {
            cout << "*** " << players[turn] << " wins! Congratulations! ***\n\n";
            return;
        }
        if (checkDraw()) {
            cout << "*** It's a draw! Well played! ***\n\n";
            return;
        }

        turn = 1 - turn;   // switch player
    }
}

// ─────────────────────────────────────────
//  Main  (replay loop)
// ─────────────────────────────────────────
int main() {
    cout << "=============================\n";
    cout << "     TIC TAC TOE  in C++    \n";
    cout << "=============================\n\n";

    string p1, p2;
    cout << "Enter Player 1 name: "; cin >> p1;
    cout << "Enter Player 2 name: "; cin >> p2;

    char again;
    do {
        playGame(p1, p2);

        cout << "Play again? (y/n): ";
        cin >> again;
        cout << "\n";
    } while (again == 'y' || again == 'Y');

    cout << "Thanks for playing! Goodbye.\n";
    return 0;
}
