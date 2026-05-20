/**
 * Bot LV3 cpp implementation
 *
 */

#include "bot_lv3.h"

/* ---------- Importing ---------- */

#include <algorithm>
#include <cstdlib>
#include <limits>
#include <sstream>

#include "../../utils/logger.h"
#include "../logic.h"

/* ---------- Definitions ---------- */

/**
 * MÃ´ táº£:
 *   Constructor cá»§a BotLevel3.
 */
BotLevel3::BotLevel3(const BotLevel& _level, const char& _symbol)
    : BotLevel2(_level, _symbol) {
}

/**
 * MÃ´ táº£:
 *   Destructor cá»§a BotLevel3.
 */
BotLevel3::~BotLevel3() {
}

/**
 * MÃ´ táº£:
 *   Tráº£ vá» nÆ°á»›c Ä‘i cá»§a bot HARD.
 *
 * Hoan thien:
 *   - BÆ°á»›c 1: Gá»i hard_level Ä‘á»ƒ tÃ¬m nÆ°á»›c Ä‘i tá»‘i Æ°u
 *   - BÆ°á»›c 2: Náº¿u khÃ´ng tÃ¬m Ä‘Æ°á»£c â†’ fallback vá» logic cá»§a BotLevel2
 */
pII BotLevel3::getMove(char board[][BOARD_N_MAX], const int size, const int goal, EndRule rule) {
    // Hoan thien: gá»i hard_level
    // Hoan thien: fallback náº¿u cáº§n
    const pII move = hard_level(board, size, goal, rule);
    if (move.first >= 0 && move.second >= 0) {
        return move;
    }

    return BotLevel2::getMove(board, size, goal, rule);
}

/**
 * MÃ´ táº£:
 *   Logic nÃ¢ng cao cho bot HARD.
 *   CÃ³ thá»ƒ sá»­ dá»¥ng:
 *   - minimax
 *   - alpha-beta pruning
 *   - heuristic scoring
 *
 * Hoan thien:
 *   - BÆ°á»›c 1: Duyá»‡t cÃ¡c nÆ°á»›c Ä‘i há»£p lá»‡
 *   - BÆ°á»›c 2: ÄÃ¡nh giÃ¡ tá»«ng nÆ°á»›c (score)
 *   - BÆ°á»›c 3: Chá»n nÆ°á»›c cÃ³ score tá»‘t nháº¥t
 *   - TrÆ°á»ng há»£p biÃªn: khÃ´ng cÃ²n nÆ°á»›c Ä‘i
 */
pII BotLevel3::hard_level(char board[][BOARD_N_MAX], const int size, const int goal, EndRule rule) {
    // Hoan thien: implement thuáº­t toÃ¡n nÃ¢ng cao
    const int dx[4] = {0, 1, 1, 1};
    const int dy[4] = {1, 0, 1, -1};

    const auto inBoard = [&](const int row, const int col) {
        return row >= 0 && row < size && col >= 0 && col < size;
    };

    const auto lineScore = [&](const int row, const int col, const char currentSymbol) {
        int bestScore = 0;

        for (int dir = 0; dir < 4; ++dir) {
            int count = 1;
            int openEnds = 0;

            int nextRow = row + dx[dir];
            int nextCol = col + dy[dir];
            while (inBoard(nextRow, nextCol) && board[nextRow][nextCol] == currentSymbol) {
                ++count;
                nextRow += dx[dir];
                nextCol += dy[dir];
            }
            if (inBoard(nextRow, nextCol) && board[nextRow][nextCol] == ' ') {
                ++openEnds;
            }

            nextRow = row - dx[dir];
            nextCol = col - dy[dir];
            while (inBoard(nextRow, nextCol) && board[nextRow][nextCol] == currentSymbol) {
                ++count;
                nextRow -= dx[dir];
                nextCol -= dy[dir];
            }
            if (inBoard(nextRow, nextCol) && board[nextRow][nextCol] == ' ') {
                ++openEnds;
            }

            int score = count * count * 10;
            if (count >= goal) {
                score = SCORE_INF;
            } else if (openEnds == 2) {
                score *= 3;
            } else if (openEnds == 1) {
                score *= 2;
            } else {
                score /= 2;
            }

            bestScore = std::max(bestScore, score);
        }

        return bestScore;
    };

    pII bestMove = {-1, -1};
    int bestScore = std::numeric_limits<int>::min();
    const int center = size / 2;

    for (int row = 0; row < size; ++row) {
        for (int col = 0; col < size; ++col) {
            if (board[row][col] != ' ') {
                continue;
            }

            board[row][col] = symbol;
            if (Logic::checkWin(board, size, symbol, goal, rule)) {
                board[row][col] = ' ';
                return {row, col};
            }
            const int attackScore = lineScore(row, col, symbol);
            board[row][col] = ' ';

            board[row][col] = op_symbol;
            const bool blocksWin = Logic::checkWin(board, size, op_symbol, goal, rule);
            const int defendScore = lineScore(row, col, op_symbol);
            board[row][col] = ' ';

            const int centerBonus = size - (std::abs(row - center) + std::abs(col - center));
            int score = attackScore * 2 + defendScore + centerBonus;
            if (blocksWin) {
                score += SCORE_INF / 2;
            }

            if (score > bestScore) {
                bestScore = score;
                bestMove = {row, col};
            }
        }
    }

    return bestMove;
}
