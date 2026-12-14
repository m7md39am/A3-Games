#include "SUS_Game.h"
#include <cctype>
#include <iostream>
#include <limits>

// ==================== SUSBoard ====================

SUSBoard::SUSBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

int SUSBoard::count_sus_sequences() const {
    int total = 0;
    auto is_sus = [](char a, char b, char c) {
        return a == 'S' && b == 'U' && c == 'S';
    };

    for (int i = 0; i < 3; ++i) {
        if (is_sus(board[i][0], board[i][1], board[i][2])) ++total;
        if (is_sus(board[0][i], board[1][i], board[2][i])) ++total;
    }

    if (is_sus(board[0][0], board[1][1], board[2][2])) ++total;
    if (is_sus(board[0][2], board[1][1], board[2][0])) ++total;

    return total;
}

int SUSBoard::player_index(char symbol) const {
    return (symbol == '2') ? 1 : 0;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char ch = static_cast<char>(std::toupper(static_cast<unsigned char>(move.get_symbol())));

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    if (ch != 'S' && ch != 'U') {
        return false;
    }

    int before = count_sus_sequences();
    board[x][y] = ch;
    int after = count_sus_sequences();

    int current_idx = n_moves % 2;
    scores[current_idx] += (after - before);
    ++n_moves;
    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 9) return false;
    int idx = player_index(player.get_symbol());
    return scores[idx] > scores[1 - idx];
}

bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < 9) return false;
    int idx = player_index(player.get_symbol());
    return scores[idx] < scores[1 - idx];
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < 9) return false;
    return scores[0] == scores[1];
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, 'S');
                moves.emplace_back(i, j, 'U');
            }
        }
    }
    return moves;
}

int SUSBoard::get_score(int idx) const {
    if (idx < 0 || idx > 1) return 0;
    return scores[idx];
}

// ==================== SUSConsoleUI ====================

SUSConsoleUI::SUSConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char id_symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM || type == bgf::PlayerType::AI) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, id_symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, id_symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player 1", '1'),
        create_player("Player 2", '2')
    };
}

std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter;

    std::cout << "\n" << player.get_name() << ", enter row (0-2), col (0-2), and letter (S or U): ";
    while (true) {
        if (std::cin >> x >> y >> letter) {
            letter = static_cast<char>(std::toupper(static_cast<unsigned char>(letter)));
            if (letter == 'S' || letter == 'U') {
                return bgf::Move<char>(x, y, letter);
            }
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row (0-2), col (0-2), and S or U: ";
    }
}
