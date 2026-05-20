/**
 * Bot LV3 header file
 *
 */

#pragma once

/* ---------- Importing ---------- */

#include "../setup.h"
#include "bot_lv2.h"

/* ---------- Declarations ---------- */

/**
 * MÃ´ táº£:
 *   BotLevel3 lÃ  bot má»©c Ä‘á»™ HARD.
 *   Káº¿ thá»«a tá»« BotLevel2 vÃ  má»Ÿ rá»™ng thÃªm chiáº¿n lÆ°á»£c nÃ¢ng cao.
 *
 *   Chiáº¿n lÆ°á»£c dá»± kiáº¿n:
 *   - Sá»­ dá»¥ng heuristic máº¡nh hÆ¡n hoáº·c thuáº­t toÃ¡n nhÆ° minimax/alpha-beta
 *   - ÄÃ¡nh giÃ¡ tráº¡ng thÃ¡i board Ä‘á»ƒ chá»n nÆ°á»›c Ä‘i tá»‘i Æ°u
 *
 * Äáº§u vÃ o:
 *   - board, size, goal
 *
 * Äáº§u ra:
 *   - Má»™t nÆ°á»›c Ä‘i tá»‘t nháº¥t cÃ³ thá»ƒ (row, col)
 *
 * TÃ¡c dá»¥ng phá»¥:
 *   - KhÃ´ng cÃ³
 *
 * NOTE:
 *   - ÄÃ¢y lÃ  level cao nháº¥t â†’ nÃªn cÃ³ chiáº¿n lÆ°á»£c "cÃ³ suy nghÄ©"
 *   - CÃ³ thá»ƒ tá»‘n nhiá»u thá»i gian tÃ­nh toÃ¡n hÆ¡n
 */
class BotLevel3 : public BotLevel2 {
   protected:
    /**
     * MÃ´ táº£:
     *   HÃ m xá»­ lÃ½ logic nÃ¢ng cao cho bot HARD.
     *   CÃ³ thá»ƒ chá»©a:
     *   - minimax
     *   - alpha-beta pruning
     *   - heuristic scoring
     *
     * Äáº§u vÃ o:
     *   - board: tráº¡ng thÃ¡i bÃ n cá»
     *   - size: kÃ­ch thÆ°á»›c
     *   - goal: Ä‘iá»u kiá»‡n tháº¯ng
     *
     * Äáº§u ra:
     *   - pII: nÆ°á»›c Ä‘i tá»‘i Æ°u
     *
     * TÃ¡c dá»¥ng phá»¥:
     *   - KhÃ´ng cÃ³
     */
    pII hard_level(char board[][BOARD_N_MAX], const int size, const int goal, EndRule rule);

   public:
    /**
     * MÃ´ táº£:
     *   Constructor cá»§a BotLevel3.
     */
    BotLevel3(const BotLevel& _level, const char& _symbol);

    /**
     * MÃ´ táº£:
     *   Destructor cá»§a BotLevel3.
     */
    ~BotLevel3() override;

    /**
     * MÃ´ táº£:
     *   Láº¥y nÆ°á»›c Ä‘i cá»§a bot HARD.
     *
     *   Thá»© tá»± Æ°u tiÃªn cÃ³ thá»ƒ:
     *   1. DÃ¹ng thuáº­t toÃ¡n nÃ¢ng cao (hard_level)
     *   2. Fallback vá» logic cá»§a BotLevel2 náº¿u cáº§n
     *
     * Äáº§u vÃ o:
     *   - board, size, goal
     *
     * Äáº§u ra:
     *   - pII: nÆ°á»›c Ä‘i
     *
     * TÃ¡c dá»¥ng phá»¥:
     *   - KhÃ´ng cÃ³
     */
    pII getMove(char board[][BOARD_N_MAX], const int size, const int goal, EndRule rule = EndRule::NONE) override;
};
