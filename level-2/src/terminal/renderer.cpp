/**
 * Terminal Renderer cpp implementation
 */

#include "renderer.h"

/* ---------- Importing ---------- */

#include <iomanip>
#include <iostream>

#include "../game/setup.h"
#include "../utils/config.h"

/* ---------- Definitions ---------- */

TerminalRenderer::TerminalRenderer() : I_Renderer() {
}

TerminalRenderer::~TerminalRenderer() {
}

void TerminalRenderer::init(const RunConfig& config) {
    (void)config;
}

void TerminalRenderer::clearScreen() {
    std::cout << "\033[2J\033[H";
}

void TerminalRenderer::showSelectMenu(SelectType selectType, int context) {
    switch (selectType) {
        case SelectType::TITLE_UI:
            std::cout << "========== TIC TAC TOE ==========\n";
            break;
        case SelectType::GAME_CONFIG_UI:
            std::cout << "Configure game:\n"
                      << "Board size (" << BOARD_N_MIN << "-" << BOARD_N_MAX << "):\n"
                      << "Winning goal (3-size):\n"
                      << "Game mode:\n"
                      << "1. PVP (Player vs Player)\n"
                      << "2. PVE (Player vs Bot)\n"
                      << "3. EVE (Bot vs Bot)\n"
                      << "Enter size, goal, and mode on separate lines:\n";
            break;
        case SelectType::SIZE_UI:
            std::cout << "Enter board size (" << BOARD_N_MIN << "-" << BOARD_N_MAX << "): ";
            break;
        case SelectType::GOAL_UI:
            std::cout << "Enter winning goal (3-" << context << "): ";
            break;
        case SelectType::GAME_MODE_UI:
            std::cout << "Select game mode:\n"
                      << "1. PVP (Player vs Player)\n"
                      << "2. PVE (Player vs Bot)\n"
                      << "3. EVE (Bot vs Bot)\n"
                      << "Your choice: ";
            break;
        case SelectType::BOT_LEVEL_UI:
            std::cout << "Select bot level:\n"
                      << "1. EASY\n"
                      << "2. MEDIUM\n"
                      << "3. HARD\n"
                      << "Your choice: ";
            break;
        case SelectType::MUL_BOT_LEVEL_UI:
            std::cout << "Select level for bot " << context + 1 << ":\n"
                      << "1. EASY\n"
                      << "2. MEDIUM\n"
                      << "3. HARD\n"
                      << "Your choice: ";
            break;
        case SelectType::PLAYER_UI:
            std::cout << "Enter row and column (0-based, one number per line):\n";
            break;
        default:
            std::cout << "Invalid menu type.\n";
            break;
    }
}

void TerminalRenderer::showInvalidSelect(SelectType selectType, int context) {
    (void)selectType;
    if (context == NO_CONTEXT) {
        std::cout << "Invalid selection. Please try again.\n";
    } else {
        std::cout << "Invalid selection (" << context << "). Please try again.\n";
    }
}

void TerminalRenderer::showValidSelect(SelectType selectType, int context) {
    std::cout << "Selected ";
    switch (selectType) {
        case SelectType::SIZE_UI:
            std::cout << "board size: " << context;
            break;
        case SelectType::GOAL_UI:
            std::cout << "winning goal: " << context;
            break;
        case SelectType::GAME_MODE_UI:
        case SelectType::GAME_CONFIG_UI:
            std::cout << "game mode: " << modeToString(context);
            break;
        case SelectType::BOT_LEVEL_UI:
        case SelectType::MUL_BOT_LEVEL_UI:
            std::cout << "bot level: " << botToString(context);
            break;
        default:
            std::cout << "value: " << context;
            break;
    }
    std::cout << "\n";
}

void TerminalRenderer::displayBoard(const char board[][BOARD_N_MAX], const int size) {
    // Header cột
    std::cout << "     ";
    for (int col = 0; col < size; ++col) {
        std::cout << std::setw(3) << col << " ";
    }
    std::cout << '\n';

    // Đường kẻ ngang
    std::cout << "    ";
    for (int col = 0; col < size; ++col) {
        std::cout << "----";
    }
    std::cout << "-\n";

    for (int row = 0; row < size; ++row) {
        // In row index
        std::cout << std::setw(3) << row << " |";

        // In từng ô
        for (int col = 0; col < size; ++col) {
            const char cell = board[row][col] == '\0' ? ' ' : board[row][col];
            std::cout << " " << cell << " |";
        }
        std::cout << '\n';

        // Đường kẻ ngang
        std::cout << "    ";
        for (int col = 0; col < size; ++col) {
            std::cout << "----";
        }
        std::cout << "-\n";
    }
}

void TerminalRenderer::showPlayer(int player, bool is_bot) {
    const char symbol = player == 0 ? 'X' : 'O';
    std::cout << "Player " << player + 1 << " (" << symbol << ")";
    if (is_bot) {
        std::cout << " [Bot]";
    }
    std::cout << "'s turn.\n";
}

void TerminalRenderer::showMove(const int row, const int col) {
    std::cout << "Move played at (" << row << ", " << col << ").\n";
}

void TerminalRenderer::showInvalidMove() {
    std::cout << "Invalid move. The cell is out of range or already occupied.\n";
}

void TerminalRenderer::showResult(const int winner, const bool is_bot, const WinLine* winLine) {
    if (winner == DRAW_RESULT) {
        std::cout << "Game result: draw.\n";
        return;
    }

    std::cout << "Game result: Player " << winner + 1;
    if (is_bot) {
        std::cout << " [Bot]";
    }
    std::cout << " wins!\n";

    if (winLine && !winLine->cells.empty()) {
        std::cout << "Winning line:";
        for (const auto& [row, col] : winLine->cells) {
            std::cout << " (" << row << ", " << col << ")";
        }
        std::cout << '\n';
    }
}

void TerminalRenderer::printResult(const GameResult& gameResult) {
    std::cout << gameResult.winner << ' ' << gameResult.turns << '\n';
}

void TerminalRenderer::close() {
    std::cout.flush();
}
