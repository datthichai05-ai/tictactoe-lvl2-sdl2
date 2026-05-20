/**
 * Bot LV2 header file
 *
 */

#pragma once

/* ---------- Importing ---------- */

#include "../setup.h"
#include "bot_lv1.h"

/* ---------- Declarations ---------- */

/**
 * MÃ´ táº£:
 *   BotLevel2 lÃ  bot má»©c Ä‘á»™ MEDIUM.
 *   Káº¿ thá»«a tá»« BotLevel1 (random) nhÆ°ng bá»• sung chiáº¿n lÆ°á»£c cÆ¡ báº£n:
 *   - Æ¯u tiÃªn nÆ°á»›c Ä‘i tháº¯ng ngay
 *   - Cháº·n nÆ°á»›c Ä‘i tháº¯ng cá»§a Ä‘á»‘i thá»§
 *   - Náº¿u khÃ´ng cÃ³ thÃ¬ dÃ¹ng heuristic Ä‘Æ¡n giáº£n hoáº·c fallback random
 *
 * Äáº§u vÃ o:
 *   - board, size, goal
 *
 * Äáº§u ra:
 *   - Má»™t nÆ°á»›c Ä‘i há»£p lá»‡ (row, col)
 *
 * TÃ¡c dá»¥ng phá»¥:
 *   - KhÃ´ng cÃ³
 *
 * NOTE:
 *   - ÄÃ¢y lÃ  bot trung cáº¥p, chÆ°a dÃ¹ng minimax
 *   - Logic chá»§ yáº¿u dá»±a trÃªn kiá»ƒm tra cá»¥c bá»™
 */
class BotLevel2 : public BotLevel1 {
   protected:
    /**
     * MÃ´ táº£:
     *   Ãp dá»¥ng heuristic Ä‘Æ¡n giáº£n Ä‘á»ƒ chá»n nÆ°á»›c Ä‘i tá»‘t hÆ¡n random.
     *
     * Äáº§u vÃ o:
     *   - board: tráº¡ng thÃ¡i bÃ n cá»
     *   - size: kÃ­ch thÆ°á»›c
     *   - goal: Ä‘iá»u kiá»‡n tháº¯ng
     *   - botSymbol: kÃ½ hiá»‡u bot
     *   - playerSymbol: kÃ½ hiá»‡u Ä‘á»‘i thá»§
     *
     * Äáº§u ra:
     *   - pII: nÆ°á»›c Ä‘i Ä‘Æ°á»£c Ä‘Ã¡nh giÃ¡ lÃ  tá»‘t
     *
     * TÃ¡c dá»¥ng phá»¥:
     *   - KhÃ´ng cÃ³
     */
    pII simple_heuristic(char board[][BOARD_N_MAX], const int size, const int goal, const char botSymbol, const char playerSymbol, EndRule rule);

   public:
    /**
     * MÃ´ táº£:
     *   Constructor cá»§a BotLevel2.
     */
    BotLevel2(const BotLevel& _level, const char& _symbol);

    /**
     * MÃ´ táº£:
     *   Destructor cá»§a BotLevel2.
     */
    ~BotLevel2() override;

    /**
     * MÃ´ táº£:
     *   Láº¥y nÆ°á»›c Ä‘i cá»§a bot MEDIUM.
     *   Sá»­ dá»¥ng heuristic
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
