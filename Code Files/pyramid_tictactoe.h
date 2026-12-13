#ifndef PYRAMID_TICTACTOE_H
#define PYRAMID_TICTACTOE_H

// Prints the pyramid board
void printBoard(const char b[]);

// True if player p has three in a line
bool hasWon(const char b[], char p);

// Returns the chosen cell index (0-8), or -1 if input ends
int readMove(const char b[], char p);

// Plays one full game
void playGame();

#endif
