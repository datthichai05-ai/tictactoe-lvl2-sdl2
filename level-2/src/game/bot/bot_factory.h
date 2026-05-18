/**
 * Bot Factory header file
 *
 */

#pragma once

/* ---------- Importing ---------- */

#include "../setup.h"
#include "bot.h"

/* ---------- Declarations ---------- */

/**
 * MÃ´ táº£:
 *   BotFactory lÃ  lá»›p chá»‹u trÃ¡ch nhiá»‡m táº¡o (instantiate) cÃ¡c Ä‘á»‘i tÆ°á»£ng Bot
 *   dá»±a trÃªn BotLevel Ä‘Æ°á»£c chá»n.
 *
 *   GiÃºp tÃ¡ch logic khá»Ÿi táº¡o bot ra khá»i Engine:
 *   - Engine khÃ´ng cáº§n biáº¿t chi tiáº¿t cÃ¡c class bot cá»¥ thá»ƒ
 *   - Dá»… má»Ÿ rá»™ng thÃªm bot má»›i (chá»‰ cáº§n sá»­a factory)
 *
 * Äáº§u vÃ o:
 *   - level: má»©c Ä‘á»™ bot (EASY, MEDIUM, HARD, ...)
 *   - symbol: kÃ½ hiá»‡u cá»§a bot ('X' hoáº·c 'O')
 *
 * Äáº§u ra:
 *   - Con trá» Bot* tÆ°Æ¡ng á»©ng vá»›i level
 *
 * TÃ¡c dá»¥ng phá»¥:
 *   - Cáº¥p phÃ¡t bá»™ nhá»› Ä‘á»™ng (new Bot)
 *
 * NOTE:
 *   - Caller chá»‹u trÃ¡ch nhiá»‡m delete con trá» tráº£ vá»
 *   - CÃ³ thá»ƒ má»Ÿ rá»™ng báº±ng cÃ¡ch thÃªm case trong createBot
 */
class BotFactory {
   public:
    /**
     * MÃ´ táº£:
     *   Táº¡o bot tÆ°Æ¡ng á»©ng vá»›i level.
     *
     * Äáº§u vÃ o:
     *   - level: má»©c Ä‘á»™ bot
     *   - symbol: kÃ½ hiá»‡u bot
     *
     * Äáº§u ra:
     *   - Bot*: con trá» tá»›i bot Ä‘Æ°á»£c táº¡o
     *
     * TÃ¡c dá»¥ng phá»¥:
     *   - Cáº¥p phÃ¡t bá»™ nhá»› Ä‘á»™ng
     *
     * Hoan thien:
     *   - ThÃªm há»— trá»£ cho nhiá»u loáº¡i bot hÆ¡n
     *   - Xá»­ lÃ½ trÆ°á»ng há»£p level khÃ´ng há»£p lá»‡
     */
    static Bot* createBot(BotLevel level, const char& symbol);
};