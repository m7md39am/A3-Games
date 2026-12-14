#include "FourInARow_Game.h"
#include <iostream>
#include <limits>

// ==================== FourInARowBoard ====================

FourInARowBoard::FourInARowBoard()
    : bgf::Board<char>(6, 7, BLANK) {
}

bool FourInARowBoard::update_board(const bgf::Move<char>& move) {
    int col = move.get_y();
    char sym = move.get_symbol();

    if (col < 0 || col >= columns) {
        return false;
    }

    // Drop the symbol to the lowest empty row in the chosen column
    for (int r = rows - 1; r >= 0; --r) {
        if (board[r][col] == BLANK) {
            board[r][col] = sym;
            ++n_moves;
            return true;
        }
    }

    return false; // Column is full
}

bool FourInARowBoard::is_win(const bgf::Player<char>& player) const {
    char sym = player.get_symbol();

    // Horizontal check
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c <= columns - 4; ++c) {
            if (board[r][c] == sym && board[r][c + 1] == sym &&
                board[r][c + 2] == sym && board[r][c + 3] == sym) {
                return true;
            }
        }
    }

    // Vertical check
    for (int r = 0; r <= rows - 4; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == sym && board[r + 1][c] == sym &&
                board[r + 2][c] == sym && board[r + 3][c] == sym) {
                return true;
            }
        }
    }

    // Diagonal down-right (\)
    for (int r = 0; r <= rows - 4; ++r) {
        for (int c = 0; c <= columns - 4; ++c) {
            if (board[r][c] == sym && board[r + 1][c + 1] == sym &&
                board[r + 2][c + 2] == sym && board[r + 3][c + 3] == sym) {
                return true;
            }
        }
    }

    // Diagonal up-right (/)
    for (int r = 3; r < rows; ++r) {
        for (int c = 0; c <= columns - 4; ++c) {
            if (board[r][c] == sym && board[r - 1][c + 1] == sym &&
                board[r - 2][c + 2] == sym && board[r - 3][c + 3] == sym) {
                return true;
            }
        }
    }

    return false;
}

bool FourInARowBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == rows * columns && !is_win(player);
}

std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int c = 0; c < columns; ++c) {
        for (int r = rows - 1; r >= 0; --r) {
            if (board[r][c] == BLANK) {
                moves.emplace_back(r, c, symbol);
                break;
            }
        }
    }
    return moves;
}

// ==================== FourInARowConsoleUI ====================

FourInARowConsoleUI::FourInARowConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInARowConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM || type == bgf::PlayerType::AI) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player 1 (X)", 'X'),
        create_player("Player 2 (O)", 'O')
    };
}

std::optional<bgf::Move<char>> FourInARowConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int col;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol() << "), choose column (0-6): ";
    while (!(std::cin >> col)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter column (0-6): ";
    }
    return bgf::Move<char>(0, col, player.get_symbol());
}
