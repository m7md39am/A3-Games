#include <iostream>
#include <limits>

using namespace std;

// Cells 0..8: top (0), middle row (1..3), base (4..8)
const int LINES[7][3] = {
    {1, 2, 3},                          // horizontal: middle row
    {4, 5, 6}, {5, 6, 7}, {6, 7, 8},    // horizontal: base
    {0, 2, 6},                          // vertical
    {0, 1, 4}, {0, 3, 8}                // diagonal
};

// Empty cells show their number (1..9)
void printBoard(const char b[]) {
    auto cell = [&](int i) { cout << ' ' << b[i] << " |"; };

    cout << "\n        +---+\n        |";
    cell(0);
    cout << "\n    +---+---+---+\n    |";
    for (int i = 1; i <= 3; i++) cell(i);
    cout << "\n+---+---+---+---+---+\n|";
    for (int i = 4; i <= 8; i++) cell(i);
    cout << "\n+---+---+---+---+---+\n\n";
}

bool hasWon(const char b[], char p) {
    for (const auto& line : LINES)
        if (b[line[0]] == p && b[line[1]] == p && b[line[2]] == p)
            return true;
    return false;
}

// Returns the chosen cell index, or -1 if input ends
int readMove(const char b[], char p) {
    int n;
    while (true) {
        cout << "Player " << p << ", choose a cell (1-9): ";
        if (cin >> n) {
            if (n >= 1 && n <= 9 && b[n - 1] != 'X' && b[n - 1] != 'O')
                return n - 1;
        } else {
            if (cin.eof()) return -1;
            cin.clear();
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid move, try again.\n";
    }
}

void playGame() {
    char board[9] = {'1', '2', '3', '4', '5', '6', '7', '8', '9'};
    char player = 'X';

    for (int turn = 0; turn < 9; turn++) {
        printBoard(board);
        int move = readMove(board, player);
        if (move < 0) return;
        board[move] = player;

        if (hasWon(board, player)) {
            printBoard(board);
            cout << "Player " << player << " wins!\n";
            return;
        }
        player = (player == 'X') ? 'O' : 'X';
    }
    printBoard(board);
    cout << "It's a draw!\n";
}

int main() {
    char again = 'n';
    cout << "=== Pyramid Tic-Tac-Toe ===\n";
    do {
        playGame();
        cout << "Play again? (y/n): ";
        if (!(cin >> again)) break;
    } while (again == 'y' || again == 'Y');
    return 0;
}
