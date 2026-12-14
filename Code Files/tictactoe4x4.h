#ifndef TICTACTOE4X4_H
#define TICTACTOE4X4_H

const int SIZE = 4;

// Puts the tokens in their starting positions
void initBoard(char b[SIZE][SIZE]);

// Prints the board with row and column numbers
void printBoard(const char b[SIZE][SIZE]);

// True if the move is one step (not diagonal) to an empty square
bool isValidMove(const char b[SIZE][SIZE], char p, int r1, int c1, int r2, int c2);

// True if player p has at least one possible move
bool canMove(const char b[SIZE][SIZE], char p);

// True if player p has three tokens in a line
bool hasWon(const char b[SIZE][SIZE], char p);

// Plays one full game
void playGame();

#endif
