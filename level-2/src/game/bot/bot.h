/**
 * Bot header file
 *
 */

#pragma once

/* ---------- Importing ---------- */

#include "../setup.h"

/* ---------- Declarations ---------- */

/**
 * MÃ´ táº£:
 *   Class Bot lÃ  abstract base class cho táº¥t cáº£ cÃ¡c bot trong game.
 *   CÃ¡c bot cá»¥ thá»ƒ (Easy, Medium, Hard, ...) sáº½ káº¿ thá»«a class nÃ y
 *   vÃ  implement hÃ m getMove().
 *
 *   Bot chá»‹u trÃ¡ch nhiá»‡m:
 *   - PhÃ¢n tÃ­ch tráº¡ng thÃ¡i board
 *   - Quyáº¿t Ä‘á»‹nh nÆ°á»›c Ä‘i tiáº¿p theo
 *
 * Äáº§u vÃ o:
 *   - Tráº¡ng thÃ¡i board, kÃ­ch thÆ°á»›c, goal
 *
 * Äáº§u ra:
 *   - Má»™t nÆ°á»›c Ä‘i (row, col)
 *
 * TÃ¡c dá»¥ng phá»¥:
 *   - KhÃ´ng cÃ³ (chá»‰ Ä‘á»c board)
 *
 * NOTE:
 *   - ÄÃ¢y lÃ  abstract class (cÃ³ hÃ m pure virtual)
 */
class Bot {
   protected:
    const BotLevel level;  // má»©c Ä‘á»™ khÃ³ cá»§a bot
    const char symbol;     // kÃ½ hiá»‡u cá»§a bot ('X' hoáº·c 'O')
    const char op_symbol;  // kÃ½ hiá»‡u Ä‘á»‘i thá»§

   public:
    /**
     * MÃ´ táº£:
     *   Constructor khá»Ÿi táº¡o bot.
     *
     * Äáº§u vÃ o:
     *   - _level: má»©c Ä‘á»™ bot
     *   - _symbol: kÃ½ hiá»‡u bot
     *
     * Äáº§u ra:
     *   - KhÃ´ng cÃ³
     *
     * TÃ¡c dá»¥ng phá»¥:
     *   - Thiáº¿t láº­p symbol vÃ  op_symbol
     *
     * NOTE:
     *   - op_symbol thÆ°á»ng lÃ  kÃ½ hiá»‡u cÃ²n láº¡i ('X' <-> 'O')
     */
    Bot(const BotLevel& _level, const char& _symbol);

    /**
     * MÃ´ táº£:
     *   Destructor áº£o Ä‘á»ƒ Ä‘áº£m báº£o polymorphism hoáº¡t Ä‘á»™ng Ä‘Ãºng.
     */
    virtual ~Bot();

    /**
     * MÃ´ táº£:
     *   HÃ m quyáº¿t Ä‘á»‹nh nÆ°á»›c Ä‘i cá»§a bot.
     *
     * Äáº§u vÃ o:
     *   - board: tráº¡ng thÃ¡i bÃ n cá»
     *   - size: kÃ­ch thÆ°á»›c board
     *   - goal: sá»‘ quÃ¢n cáº§n Ä‘á»ƒ tháº¯ng
     *
     * Äáº§u ra:
     *   - pII: cáº·p (row, col) lÃ  nÆ°á»›c Ä‘i
     *
     * TÃ¡c dá»¥ng phá»¥:
     *   - KhÃ´ng cÃ³
     *
     * NOTE:
     *   - Pháº£i Ä‘Æ°á»£c implement bá»Ÿi cÃ¡c class káº¿ thá»«a
     */
    virtual pII getMove(char board[][BOARD_N_MAX], const int size, const int goal, EndRule rule = EndRule::NONE) = 0;
};
