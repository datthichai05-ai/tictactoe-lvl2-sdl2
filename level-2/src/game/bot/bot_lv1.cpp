/**
 * Bot LV1 cpp implementation
 *
 */

#include "bot_lv1.h"

/* ---------- Importing ---------- */

#include <random>
#include <sstream>
#include <vector>

#include "../../utils/logger.h"

/* ---------- Definitions ---------- */

/**
 * MÃ´ táº£:
 *   Constructor cá»§a BotLevel1.
 *
 * Äáº§u vÃ o:
 *   - _level: má»©c Ä‘á»™ bot
 *   - _symbol: kÃ½ hiá»‡u bot
 *
 * Äáº§u ra:
 *   - KhÃ´ng cÃ³
 *
 * TÃ¡c dá»¥ng phá»¥:
 *   - Gá»i constructor cá»§a lá»›p cha Bot
 */
BotLevel1::BotLevel1(const BotLevel& _level, const char& _symbol)
    : Bot(_level, _symbol) {
}

/**
 * MÃ´ táº£:
 *   Destructor cá»§a BotLevel1.
 *
 * Äáº§u vÃ o:
 *   - KhÃ´ng cÃ³
 *
 * Äáº§u ra:
 *   - KhÃ´ng cÃ³
 *
 * TÃ¡c dá»¥ng phá»¥:
 *   - KhÃ´ng cÃ³
 */
BotLevel1::~BotLevel1() {
}

/**
 * MÃ´ táº£:
 *   Tráº£ vá» nÆ°á»›c Ä‘i cá»§a bot level EASY.
 *
 * Äáº§u vÃ o:
 *   - board, size, goal
 *
 * Äáº§u ra:
 *   - pII: nÆ°á»›c Ä‘i (row, col)
 *
 * TÃ¡c dá»¥ng phá»¥:
 *   - KhÃ´ng cÃ³
 *
 * Hoan thien:
 *   - Sá»­ dá»¥ng chiáº¿n lÆ°á»£c Ä‘Æ¡n giáº£n (random)
 */
pII BotLevel1::getMove(char board[][BOARD_N_MAX], const int size, const int goal, EndRule rule) {
    // Hoan thien: cÃ³ thá»ƒ má»Ÿ rá»™ng logic trong tÆ°Æ¡ng lai
    // dÃ¹ng hÃ m random_pick(...)
    (void)goal;
    (void)rule;
    return random_pick(board, size);
}

/**
 * MÃ´ táº£:
 *   Chá»n ngáº«u nhiÃªn má»™t Ã´ trá»‘ng trÃªn bÃ n cá».
 *
 * Äáº§u vÃ o:
 *   - board, size
 *
 * Äáº§u ra:
 *   - pII: Ã´ Ä‘Æ°á»£c chá»n
 *
 * TÃ¡c dá»¥ng phá»¥:
 *   - CÃ³ thá»ƒ log debug
 *
 * Hoan thien:
 *   - BÆ°á»›c 1: Duyá»‡t toÃ n bá»™ board Ä‘á»ƒ thu tháº­p cÃ¡c Ã´ trá»‘ng
 *   - BÆ°á»›c 2: Náº¿u khÃ´ng cÃ³ Ã´ â†’ return (-1, -1)
 *   - BÆ°á»›c 3: Random chá»n má»™t Ã´ trong danh sÃ¡ch
 *   - TrÆ°á»ng há»£p biÃªn: board Ä‘áº§y
 */
pII BotLevel1::random_pick(char board[][BOARD_N_MAX], const int size) {
    // Hoan thien: implement random pick
    std::vector<pII> emptyCells;

    for (int row = 0; row < size; ++row) {
        for (int col = 0; col < size; ++col) {
            if (board[row][col] == ' ') {
                emptyCells.emplace_back(row, col);
            }
        }
    }

    if (emptyCells.empty()) {
        Logger::log("bot level EASY found no empty cell.", Logger::Level::WARNING);
        return {-1, -1};
    }

    std::uniform_int_distribution<int> distribution(0, static_cast<int>(emptyCells.size()) - 1);
    return emptyCells[distribution(getGenerator())];
}
