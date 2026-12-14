#include "Word_Game.h"
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <vector>

// ==================== WordBoard ====================

WordBoard::WordBoard(const std::string& dict_file)
    : bgf::Board<char>(3, 3, BLANK) {
    load_dictionary(dict_file);
}

void WordBoard::load_dictionary(const std::string& filename) {
    const std::vector<std::string> candidate_paths = {
        filename,
        "../" + filename,
        "../../" + filename
    };

    std::ifstream file;
    for (const auto& path : candidate_paths) {
        file.open(path);
        if (file.is_open()) {
            break;
        }
        file.clear();
    }

    if (!file.is_open()) {
        std::cerr << "Warning: Could not open " << filename << ". Make sure dic.txt is in the project folder.\n";
        return;
    }

    std::string word;
    while (file >> word) {
        if (word.size() == 3) {
            for (char& ch : word) {
                ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
            }
            dictionary.insert(word);
        }
    }
}

bool WordBoard::is_valid_word(const std::string& word) const {
    if (word.find(BLANK) != std::string::npos) return false;
    return dictionary.find(word) != dictionary.end();
}

bool WordBoard::has_formed_word() const {
    // Check rows and columns
    for (int i = 0; i < 3; ++i) {
        std::string row_word{board[i][0], board[i][1], board[i][2]};
        std::string col_word{board[0][i], board[1][i], board[2][i]};
        if (is_valid_word(row_word) || is_valid_word(col_word)) {
            return true;
        }
    }

    // Check diagonals
    std::string diag1{board[0][0], board[1][1], board[2][2]};
    std::string diag2{board[0][2], board[1][1], board[2][0]};
    return is_valid_word(diag1) || is_valid_word(diag2);
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char letter = static_cast<char>(std::toupper(static_cast<unsigned char>(move.get_symbol())));

    if (!in_bounds(x, y) || board[x][y] != BLANK || !std::isalpha(static_cast<unsigned char>(letter))) {
        return false;
    }

    board[x][y] = letter;
    ++n_moves;
    return true;
}

bool WordBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves == 0) return false;
    bool is_p1 = (player.get_symbol() == '1');
    bool moved_last = is_p1 ? (n_moves % 2 == 1) : (n_moves % 2 == 0);
    return moved_last && has_formed_word();
}

bool WordBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !has_formed_word();
}

std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                for (char ch = 'A'; ch <= 'Z'; ++ch) {
                    moves.emplace_back(i, j, ch);
                }
            }
        }
    }
    return moves;
}

// ==================== WordConsoleUI ====================

WordConsoleUI::WordConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char id_sym) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM || type == bgf::PlayerType::AI) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, id_sym);
        }
        return std::make_shared<bgf::Player<char>>(name, id_sym, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player 1", '1'),
        create_player("Player 2", '2')
    };
}

std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter;

    std::cout << "\n" << player.get_name() << ", enter row (0-2), col (0-2), and a letter (A-Z): ";
    while (true) {
        if (std::cin >> x >> y >> letter && std::isalpha(static_cast<unsigned char>(letter))) {
            letter = static_cast<char>(std::toupper(static_cast<unsigned char>(letter)));
            return bgf::Move<char>(x, y, letter);
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row (0-2), col (0-2), and a letter (A-Z): ";
    }
}
