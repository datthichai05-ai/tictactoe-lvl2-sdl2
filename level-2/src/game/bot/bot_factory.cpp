/**
 * Bot Factory cpp implementation
 *
 */

#include "bot_factory.h"

/* ---------- Importing ---------- */

#include "bot_lv1.h"
#include "bot_lv2.h"
#include "bot_lv3.h"

/* ---------- Definitions ---------- */

/**
 * MÃ´ táº£:
 *   Táº¡o Ä‘á»‘i tÆ°á»£ng Bot tÆ°Æ¡ng á»©ng vá»›i level.
 *
 * Äáº§u vÃ o:
 *   - level: má»©c Ä‘á»™ bot (EASY, MEDIUM, HARD)
 *   - symbol: kÃ½ hiá»‡u cá»§a bot ('X' hoáº·c 'O')
 *
 * Äáº§u ra:
 *   - Bot*: con trá» tá»›i bot Ä‘Æ°á»£c táº¡o (hoáº·c nullptr náº¿u khÃ´ng há»£p lá»‡)
 *
 * TÃ¡c dá»¥ng phá»¥:
 *   - Cáº¥p phÃ¡t bá»™ nhá»› Ä‘á»™ng (new)
 *
 * Hoan thien:
 *   - BÆ°á»›c 1: Kiá»ƒm tra level
 *   - BÆ°á»›c 2: Táº¡o instance bot tÆ°Æ¡ng á»©ng vá»›i level
 *   - BÆ°á»›c 3: Tráº£ vá» con trá» bot
 *   - TrÆ°á»ng há»£p biÃªn: level khÃ´ng há»£p lá»‡ â†’ tráº£ vá» nullptr
 */
Bot* BotFactory::createBot(BotLevel level, const char& symbol) {
    // Hoan thien: implement factory logic
    switch (level) {
        case BotLevel::EASY:
            // Hoan thien: táº¡o bot level EASY (vÃ­ dá»¥ BotLevel1)
            return new BotLevel1(level, symbol);

        case BotLevel::MEDIUM:
            // Hoan thien: táº¡o bot level MEDIUM (vÃ­ dá»¥ BotLevel2)
            return new BotLevel2(level, symbol);

        case BotLevel::HARD:
            // Hoan thien: táº¡o bot level HARD (vÃ­ dá»¥ BotLevel3)
            return new BotLevel3(level, symbol);

        default:
            // Hoan thien: xá»­ lÃ½ level khÃ´ng há»£p lá»‡
            return nullptr;
    }
}
