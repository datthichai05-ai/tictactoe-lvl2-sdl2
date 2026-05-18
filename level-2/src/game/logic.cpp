/**
 * Logic cpp implementation
 *
 */

#include "logic.h"

/* ---------- Importing ---------- */

#include <format>
#include <limits>
#include <sstream>

#include "../utils/logger.h"

/* ---------- Definitions ---------- */

/**
 * MÃ´ táº£: Khá»Ÿi táº¡o bÃ n cá» vá»›i kÃ½ tá»± máº·c Ä‘á»‹nh.
 * Äáº§u vÃ o: board, size
 * Äáº§u ra: KhÃ´ng cÃ³
 * TÃ¡c dá»¥ng phá»¥: Ghi dá»¯ liá»‡u vÃ o board
 * Hoan thien:
 */
void Logic::initBoard(char board[][BOARD_N_MAX], const int size) {
    for (int row = 0; row < size; ++row) {
        for (int col = 0; col < size; ++col) {
            board[row][col] = ' ';
        }
    }
}

/**
 * MÃ´ táº£: Kiá»ƒm tra nÆ°á»›c Ä‘i cÃ³ há»£p lá»‡ khÃ´ng.
 * Äáº§u vÃ o: board, size, row, col
 * Äáº§u ra: true náº¿u há»£p lá»‡
 * TÃ¡c dá»¥ng phá»¥: KhÃ´ng cÃ³
 * Hoan thien:
 */
bool Logic::isValidMove(const char board[][BOARD_N_MAX], const int size, const int row, const int col) {
    if (row < 0 || row >= size || col < 0 || col >= size) {
        return false;
    }

    return board[row][col] == ' ';
}

/**
 * MÃ´ táº£: Thá»±c hiá»‡n má»™t nÆ°á»›c Ä‘i.
 * Äáº§u vÃ o: board, row, col, symbol
 * Äáº§u ra: KhÃ´ng cÃ³
 * TÃ¡c dá»¥ng phá»¥: Ghi vÃ o board
 * Hoan thien:
 */
void Logic::makeMove(char board[][BOARD_N_MAX], const int row, const int col, const char symbol) {
    board[row][col] = symbol;
}

/**
 * MÃ´ táº£: Kiá»ƒm tra má»™t Ã´ cÃ³ pháº£i lÃ  Ä‘áº§u má»Ÿ hay khÃ´ng.
 * Äáº§u vÃ o: board, size, x, y, symbol
 * Äáº§u ra: true náº¿u lÃ  Ä‘áº§u má»Ÿ
 * TÃ¡c dá»¥ng phá»¥: KhÃ´ng cÃ³
 * Hoan thien:
 */
bool Logic::isEmptyHead(const char board[][BOARD_N_MAX], const int size, int x, int y, const char symbol) {
    (void)symbol;

    if (x < 0 || x >= size || y < 0 || y >= size) {
        return false;
    }

    return board[x][y] == ' ';
}

/**
 * MÃ´ táº£: Kiá»ƒm tra Ä‘iá»u kiá»‡n tháº¯ng.
 * Äáº§u vÃ o: board, size, symbol, goal, rule
 * Äáº§u ra: true náº¿u tháº¯ng
 * TÃ¡c dá»¥ng phá»¥: CÃ³ thá»ƒ log debug
 * Hoan thien:
 */
bool Logic::checkWin(char board[][BOARD_N_MAX], const int size, const char symbol, const int goal, EndRule rule) {
    return getWinLine(board, size, symbol, goal, rule).has_value();
}

/**
 * MÃ´ táº£: Kiá»ƒm tra tráº¡ng thÃ¡i hÃ²a.
 * Äáº§u vÃ o: board, size
 * Äáº§u ra: true náº¿u hÃ²a
 * TÃ¡c dá»¥ng phá»¥: KhÃ´ng cÃ³
 * Hoan thien:
 */
bool Logic::checkDraw(char board[][BOARD_N_MAX], const int size) {
    for (int row = 0; row < size; ++row) {
        for (int col = 0; col < size; ++col) {
            if (board[row][col] == ' ') {
                return false;
            }
        }
    }

    return true;
}

/**
 * MÃ´ táº£: Láº¥y Ä‘Æ°á»ng tháº¯ng náº¿u tá»“n táº¡i.
 * Äáº§u vÃ o: board, size, symbol, goal, rule
 * Äáº§u ra: optional WinLine
 * TÃ¡c dá»¥ng phá»¥: KhÃ´ng cÃ³
 * Hoan thien:
 */
std::optional<WinLine> Logic::getWinLine(
    const char board[][BOARD_N_MAX],
    const int size,
    const char symbol,
    const int goal,
    EndRule rule) {
    (void)rule;

    if (goal <= 0 || goal > size) {
        return std::nullopt;
    }

    const int dx[4] = {0, 1, 1, 1};
    const int dy[4] = {1, 0, 1, -1};

    const auto satisfiesEndRule = [&](const int row, const int col, const int dir) {
        if (rule == EndRule::NONE || goal == size) {
            return true;
        }

        const int beforeRow = row - dx[dir];
        const int beforeCol = col - dy[dir];
        const int afterRow = row + dx[dir] * goal;
        const int afterCol = col + dy[dir] * goal;

        const bool openBefore = isEmptyHead(board, size, beforeRow, beforeCol, symbol);
        const bool openAfter = isEmptyHead(board, size, afterRow, afterCol, symbol);
        const int openEnds = static_cast<int>(openBefore) + static_cast<int>(openAfter);

        if (rule == EndRule::OPEN_ONE) {
            return openEnds >= 1;
        }

        return openEnds == 2;
    };

    for (int row = 0; row < size; ++row) {
        for (int col = 0; col < size; ++col) {
            if (board[row][col] != symbol) {
                continue;
            }

            for (int dir = 0; dir < 4; ++dir) {
                WinLine winLine;
                bool isWin = true;

                for (int step = 0; step < goal; ++step) {
                    const int currentRow = row + dx[dir] * step;
                    const int currentCol = col + dy[dir] * step;

                    if (currentRow < 0 || currentRow >= size ||
                        currentCol < 0 || currentCol >= size ||
                        board[currentRow][currentCol] != symbol) {
                        isWin = false;
                        break;
                    }

                    winLine.cells.emplace_back(currentRow, currentCol);
                }

                if (isWin && satisfiesEndRule(row, col, dir)) {
                    return winLine;
                }
            }
        }
    }

    return std::nullopt;
}
