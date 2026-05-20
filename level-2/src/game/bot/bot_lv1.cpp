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
 * Mô tả:
 *   Constructor của BotLevel1.
 *
 * Đầu vào:
 *   - _level: mức độ bot
 *   - _symbol: ký hiệu bot
 *
 * Đầu ra:
 *   - Không có
 *
 * Tác dụng phụ:
 *   - Gọi constructor của lớp cha Bot
 */
BotLevel1::BotLevel1(const BotLevel& _level, const char& _symbol)
    : Bot(_level, _symbol) {
}

/**
 * Mô tả:
 *   Destructor của BotLevel1.
 *
 * Đầu vào:
 *   - Không có
 *
 * Đầu ra:
 *   - Không có
 *
 * Tác dụng phụ:
 *   - Không có
 */
BotLevel1::~BotLevel1() {
}

/**
 * Mô tả:
 *   Trả về nước đi của bot level EASY.
 *
 * Đầu vào:
 *   - board, size, goal
 *
 * Đầu ra:
 *   - pII: nước đi (row, col)
 *
 * Tác dụng phụ:
 *   - Không có
 *
 * TODO:
 *   - Sử dụng chiến lược đơn giản (random)
 */
pII BotLevel1::getMove(char board[][BOARD_N_MAX], const int size, const int goal, EndRule rule) {
    // Hoan thien: cÃ³ thá»ƒ má»Ÿ rá»™ng logic trong tÆ°Æ¡ng lai
    // dÃ¹ng hÃ m random_pick(...)
    (void)goal;
    (void)rule;
    return random_pick(board, size);
}

/**
 * Mô tả:
 *   Chọn ngẫu nhiên một ô trống trên bàn cờ.
 *
 * Đầu vào:
 *   - board, size
 *
 * Đầu ra:
 *   - pII: ô được chọn
 *
 * Tác dụng phụ:
 *   - Có thể log debug
 *
 * TODO:
 *   - Bước 1: Duyệt toàn bộ board để thu thập các ô trống
 *   - Bước 2: Nếu không có ô → return (-1, -1)
 *   - Bước 3: Random chọn một ô trong danh sách
 *   - Trường hợp biên: board đầy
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
