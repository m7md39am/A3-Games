#include "Numerical_Game.h"
#include <iostream>
#include <limits>

NumericalBoard::NumericalBoard()
    : bgf::Board<int>(3, 3, BLANK) {
    used_numbers.fill(false);
}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int num = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    if (num < 1 || num > 9 || used_numbers[num]) {
        return false;
    }

    bool expected_odd = (n_moves % 2 == 0);
    bool is_odd = (num % 2 == 1);
    if (expected_odd != is_odd) {
        return false;
    }

    board[x][y] = num;
    used_numbers[num] = true;
    ++n_moves;
    return true;
}

bool NumericalBoard::is_win(const bgf::Player<int>& player) const {
    auto line_sums_to_15 = [](int a, int b, int c) {
        return a != BLANK && b != BLANK && c != BLANK && (a + b + c == 15);
    };

    for (int i = 0; i < 3; ++i) {
        if (line_sums_to_15(board[i][0], board[i][1], board[i][2]) ||
            line_sums_to_15(board[0][i], board[1][i], board[2][i])) {
            return true;
        }
    }

    return line_sums_to_15(board[0][0], board[1][1], board[2][2]) ||
           line_sums_to_15(board[0][2], board[1][1], board[2][0]);
}

bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int player_symbol) const {
    std::vector<bgf::Move<int>> moves;
    int target_parity = player_symbol % 2;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                for (int num = 1; num <= 9; ++num) {
                    if (!used_numbers[num] && (num % 2 == target_parity)) {
                        moves.emplace_back(i, j, num);
                    }
                }
            }
        }
    }
    return moves;
}

NumericalConsoleUI::NumericalConsoleUI()
    : bgf::ConsoleUI<int>(3) {
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, int parity_symbol) -> std::shared_ptr<bgf::Player<int>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM || type == bgf::PlayerType::AI) {
            return std::make_shared<bgf::RandomPlayer<int>>(name, parity_symbol);
        }
        return std::make_shared<bgf::Player<int>>(name, parity_symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player 1 (Odd: 1,3,5,7,9)", 1),
        create_player("Player 2 (Even: 2,4,6,8)", 2)
    };
}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
    int x, y, num;
    bool is_odd_player = (player.get_symbol() % 2 == 1);

    std::cout << "\n" << player.get_name()
              << (is_odd_player ? " [Odd: 1,3,5,7,9]" : " [Even: 2,4,6,8]")
              << ", enter row (0-2), col (0-2), and your number: ";

    while (true) {
        if (std::cin >> x >> y >> num) {
            return bgf::Move<int>(x, y, num);
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row (0-2), col (0-2), and number: ";
    }
}
