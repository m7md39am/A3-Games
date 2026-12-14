#include "tictactoe4x4.h"
#include <iostream>
#include <cstdlib>
#include <limits>

using namespace std;

void initBoard(char b[SIZE][SIZE]) {
    for (int r = 0; r < SIZE; r++)
        for (int c = 0; c < SIZE; c++)
            b[r][c] = ' ';

    for (int c = 0; c < SIZE; c++) {
        b[0][c] = (c % 2 == 0) ? 'O' : 'X';
        b[SIZE - 1][c] = (c % 2 == 0) ? 'X' : 'O';
    }
}

void printBoard(const char b[SIZE][SIZE]) {
    cout << "\n    1   2   3   4\n  +---+---+---+---+\n";
    for (int r = 0; r < SIZE; r++) {
        cout << r + 1 << " |";
        for (int c = 0; c < SIZE; c++)
            cout << ' ' << b[r][c] << " |";
        cout << "\n  +---+---+---+---+\n";
    }
}

static bool inside(int r, int c) {
    return r >= 0 && r < SIZE && c >= 0 && c < SIZE;
}

bool isValidMove(const char b[SIZE][SIZE], char p, int r1, int c1, int r2, int c2) {
    if (!inside(r1, c1) || !inside(r2, c2)) return false;
    if (b[r1][c1] != p || b[r2][c2] != ' ') return false;
    return abs(r1 - r2) + abs(c1 - c2) == 1;
}

bool canMove(const char b[SIZE][SIZE], char p) {
    const int dr[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};

    for (int r = 0; r < SIZE; r++)
        for (int c = 0; c < SIZE; c++)
            for (int d = 0; d < 4; d++)
                if (isValidMove(b, p, r, c, r + dr[d], c + dc[d]))
                    return true;
    return false;
}

bool hasWon(const char b[SIZE][SIZE], char p) {
    // right, down, diagonal down-right, diagonal down-left
    const int dr[4] = {0, 1, 1, 1};
    const int dc[4] = {1, 0, 1, -1};

    for (int r = 0; r < SIZE; r++)
        for (int c = 0; c < SIZE; c++)
            for (int d = 0; d < 4; d++) {
                int count = 0;
                while (count < 3) {
                    int nr = r + count * dr[d];
                    int nc = c + count * dc[d];
                    if (!inside(nr, nc) || b[nr][nc] != p) break;
                    count++;
                }
                if (count == 3) return true;
            }
    return false;
}

void playGame() {
    char board[SIZE][SIZE];
    initBoard(board);
    char player = 'X';

    while (true) {
        printBoard(board);

        if (!canMove(board, player)) {
            cout << "Player " << player << " has no moves, turn skipped.\n";
            player = (player == 'X') ? 'O' : 'X';
            continue;
        }

        int r1, c1, r2, c2;
        cout << "Player " << player << " (from row col, to row col): ";
        if (!(cin >> r1 >> c1 >> r2 >> c2)) {
            if (cin.eof()) return;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Enter 4 numbers.\n";
            continue;
        }

        if (!isValidMove(board, player, r1 - 1, c1 - 1, r2 - 1, c2 - 1)) {
            cout << "Invalid move, try again.\n";
            continue;
        }

        board[r2 - 1][c2 - 1] = player;
        board[r1 - 1][c1 - 1] = ' ';

        if (hasWon(board, player)) {
            printBoard(board);
            cout << "Player " << player << " wins!\n";
            return;
        }
        player = (player == 'X') ? 'O' : 'X';
    }
}

int main() {
    char again = 'n';
    cout << "=== 4x4 Tic-Tac-Toe ===\n";
    do {
        playGame();
        cout << "Play again? (y/n): ";
        if (!(cin >> again)) break;
    } while (again == 'y' || again == 'Y');
    return 0;
}
