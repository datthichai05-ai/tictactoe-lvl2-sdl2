/**
 * Bot LV2 cpp implementation
 *
 */

#include "bot_lv2.h"

/* ---------- Importing ---------- */

#include <sstream>

#include "../../utils/logger.h"
#include "../logic.h"

/* ---------- Definitions ---------- */

/**
 * Mô tả:
 *   Constructor của BotLevel2.
 */
BotLevel2::BotLevel2(const BotLevel& _level, const char& _symbol)
    : BotLevel1(_level, _symbol) {
}

/**
 * Mô tả:
 *   Destructor của BotLevel2.
 */
BotLevel2::~BotLevel2() {
}

/**
 * Mô tả:
 *   Trả về nước đi của bot MEDIUM.
 *
 * TODO:
 *   - Gọi heuristic để chọn nước đi
 */
pII BotLevel2::getMove(char board[][BOARD_N_MAX], const int size, const int goal, EndRule rule) {
    // Hoan thien: gá»i simple_heuristic vá»›i symbol vÃ  op_symbol
    return simple_heuristic(board, size, goal, symbol, op_symbol, rule);
}

/**
 * Mô tả:
 *   Heuristic đơn giản:
 *   - Ưu tiên thắng
 *   - Chặn đối thủ
 *   - Fallback random
 *
 * TODO:
 *   - Bước 1: kiểm tra nước thắng
 *   - Bước 2: kiểm tra nước chặn
 *   - Bước 3: chọn random nếu không có
 */
pII BotLevel2::simple_heuristic(char board[][BOARD_N_MAX], const int size, const int goal, const char botSymbol, const char playerSymbol, EndRule rule) {
    // Hoan thien: implement heuristic
    for (int row = 0; row < size; ++row) {
        for (int col = 0; col < size; ++col) {
            if (board[row][col] != ' ') {
                continue;
            }

            board[row][col] = botSymbol;
            const bool canWin = Logic::checkWin(board, size, botSymbol, goal, rule);
            board[row][col] = ' ';

            if (canWin) {
                return {row, col};
            }
        }
    }

    for (int row = 0; row < size; ++row) {
        for (int col = 0; col < size; ++col) {
            if (board[row][col] != ' ') {
                continue;
            }

            board[row][col] = playerSymbol;
            const bool mustBlock = Logic::checkWin(board, size, playerSymbol, goal, rule);
            board[row][col] = ' ';

            if (mustBlock) {
                return {row, col};
            }
        }
    }

    return random_pick(board, size);
}
