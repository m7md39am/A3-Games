#include "Diamond_Game.h"
#include <cmath>
#include <iostream>
#include <limits>
#include <utility>

// ==================== DiamondBoard ====================

DiamondBoard::DiamondBoard()
    : bgf::Board<char>(5, 5, BLOCKED) {
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (is_diamond_cell(r, c)) {
                board[r][c] = BLANK;
            }
        }
    }
}

bool DiamondBoard::is_diamond_cell(int r, int c) const {
    return in_bounds(r, c) && (std::abs(r - 2) + std::abs(c - 2) <= 2);
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!is_diamond_cell(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    char sym = player.get_symbol();

    struct LineSegment {
        int dir;
        std::vector<std::pair<int, int>> cells;
    };

    std::vector<LineSegment> threes;
    std::vector<LineSegment> fours;

    // 4 directions: horizontal, vertical, main diagonal (\), anti-diagonal (/)
    const int dr[4] = {0, 1, 1, -1};
    const int dc[4] = {1, 0, 1, 1};

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] != sym) continue;

            for (int d = 0; d < 4; ++d) {
                // Check for 3-in-a-row starting at (r, c)
                bool ok3 = true;
                std::vector<std::pair<int, int>> seg3;
                for (int k = 0; k < 3; ++k) {
                    int nr = r + k * dr[d];
                    int nc = c + k * dc[d];
                    if (!is_diamond_cell(nr, nc) || board[nr][nc] != sym) {
                        ok3 = false;
                        break;
                    }
                    seg3.emplace_back(nr, nc);
                }
                if (ok3) {
                    threes.push_back({d, seg3});
                }

                // Check for 4-in-a-row starting at (r, c)
                bool ok4 = true;
                std::vector<std::pair<int, int>> seg4;
                for (int k = 0; k < 4; ++k) {
                    int nr = r + k * dr[d];
                    int nc = c + k * dc[d];
                    if (!is_diamond_cell(nr, nc) || board[nr][nc] != sym) {
                        ok4 = false;
                        break;
                    }
                    seg4.emplace_back(nr, nc);
                }
                if (ok4) {
                    fours.push_back({d, seg4});
                }
            }
        }
    }

    // Must simultaneously have a line of 3 and a line of 4 in different directions (sharing at most 1 cell)
    for (const auto& l4 : fours) {
        for (const auto& l3 : threes) {
            if (l4.dir == l3.dir) continue;

            int shared = 0;
            for (const auto& c4 : l4.cells) {
                for (const auto& c3 : l3.cells) {
                    if (c4 == c3) ++shared;
                }
            }
            if (shared <= 1) {
                return true;
            }
        }
    }

    return false;
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == PLAYABLE_CELLS && !is_win(player);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == BLANK) {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}

// ==================== DiamondConsoleUI ====================

DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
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

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row (0-4) and col (0-4) inside the diamond (not '#'): ";
    while (!(std::cin >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row (0-4) and col (0-4): ";
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}
