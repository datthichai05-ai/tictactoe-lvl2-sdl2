/**
 * Bot LV1 header file
 *
 */

#pragma once

/* ---------- Importing ---------- */

#include "../setup.h"
#include "bot.h"

/* ---------- Declarations ---------- */

/**
 * MÃ´ táº£:
 *   BotLevel1 lÃ  bot má»©c Ä‘á»™ EASY.
 *   Chiáº¿n lÆ°á»£c chÃ­nh:
 *   - Chá»n nÆ°á»›c Ä‘i ngáº«u nhiÃªn trong cÃ¡c Ã´ cÃ²n trá»‘ng.
 *
 * Äáº§u vÃ o:
 *   - Tráº¡ng thÃ¡i board, size, goal
 *
 * Äáº§u ra:
 *   - Má»™t nÆ°á»›c Ä‘i há»£p lá»‡ (row, col)
 *
 * TÃ¡c dá»¥ng phá»¥:
 *   - KhÃ´ng cÃ³
 *
 * NOTE:
 *   - ÄÃ¢y lÃ  bot Ä‘Æ¡n giáº£n, khÃ´ng cÃ³ chiáº¿n lÆ°á»£c thÃ´ng minh
 *   - PhÃ¹ há»£p Ä‘á»ƒ test hoáº·c lÃ m baseline
 */
class BotLevel1 : public Bot {
   protected:
    /**
     * MÃ´ táº£:
     *   Chá»n ngáº«u nhiÃªn má»™t Ã´ trá»‘ng trÃªn bÃ n cá».
     *
     * Äáº§u vÃ o:
     *   - board: tráº¡ng thÃ¡i bÃ n cá»
     *   - size: kÃ­ch thÆ°á»›c
     *
     * Äáº§u ra:
     *   - pII: (row, col) cá»§a Ã´ Ä‘Æ°á»£c chá»n
     *
     * TÃ¡c dá»¥ng phá»¥:
     *   - KhÃ´ng cÃ³
     *
     * NOTE:
     *   - Cáº§n Ä‘áº£m báº£o Ã´ Ä‘Æ°á»£c chá»n lÃ  há»£p lá»‡
     */
    pII random_pick(char board[][BOARD_N_MAX], const int size);

   public:
    /**
     * MÃ´ táº£:
     *   Constructor cá»§a BotLevel1.
     *
     * Äáº§u vÃ o:
     *   - _level: má»©c Ä‘á»™ bot (EASY)
     *   - _symbol: kÃ½ hiá»‡u bot
     *
     * Äáº§u ra:
     *   - KhÃ´ng cÃ³
     */
    BotLevel1(const BotLevel& _level, const char& _symbol);

    /**
     * MÃ´ táº£:
     *   Destructor cá»§a BotLevel1.
     */
    ~BotLevel1() override;

    /**
     * MÃ´ táº£:
     *   Láº¥y nÆ°á»›c Ä‘i tiáº¿p theo cá»§a bot.
     *   Vá»›i level EASY â†’ thÆ°á»ng chá»‰ gá»i random_pick.
     *
     * Äáº§u vÃ o:
     *   - board: tráº¡ng thÃ¡i bÃ n cá»
     *   - size: kÃ­ch thÆ°á»›c
     *   - goal: sá»‘ quÃ¢n cáº§n Ä‘á»ƒ tháº¯ng (Ã­t dÃ¹ng trong level nÃ y)
     *
     * Äáº§u ra:
     *   - pII: nÆ°á»›c Ä‘i (row, col)
     *
     * TÃ¡c dá»¥ng phá»¥:
     *   - KhÃ´ng cÃ³
     */
    pII getMove(char board[][BOARD_N_MAX], const int size, const int goal, EndRule rule = EndRule::NONE) override;
};
