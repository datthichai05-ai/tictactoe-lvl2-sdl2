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
 * MÃ´ táº£:
 *   Constructor cá»§a BotLevel2.
 */
BotLevel2::BotLevel2(const BotLevel& _level, const char& _symbol)
    : BotLevel1(_level, _symbol) {
}

/**
 * MÃ´ táº£:
 *   Destructor cá»§a BotLevel2.
 */
BotLevel2::~BotLevel2() {
}

/**
 * MÃ´ táº£:
 *   Tráº£ vá» nÆ°á»›c Ä‘i cá»§a bot MEDIUM.
 *
 * Hoan thien:
 *   - Gá»i heuristic Ä‘á»ƒ chá»n nÆ°á»›c Ä‘i
 */
pII BotLevel2::getMove(char board[][BOARD_N_MAX], const int size, const int goal, EndRule rule) {
    // Hoan thien: gá»i simple_heuristic vá»›i symbol vÃ  op_symbol
    return simple_heuristic(board, size, goal, symbol, op_symbol, rule);
}

/**
 * MÃ´ táº£:
 *   Heuristic Ä‘Æ¡n giáº£n:
 *   - Æ¯u tiÃªn tháº¯ng
 *   - Cháº·n Ä‘á»‘i thá»§
 *   - Fallback random
 *
 * Hoan thien:
 *   - BÆ°á»›c 1: kiá»ƒm tra nÆ°á»›c tháº¯ng
 *   - BÆ°á»›c 2: kiá»ƒm tra nÆ°á»›c cháº·n
 *   - BÆ°á»›c 3: chá»n random náº¿u khÃ´ng cÃ³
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
