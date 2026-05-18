/**
 * Bot cpp implementation
 *
 */

#include "bot.h"

/* ---------- Importing ---------- */

/* ---------- Definitions ---------- */

/**
 * MÃ´ táº£:
 *   Constructor cá»§a Bot.
 *   - Khá»Ÿi táº¡o level, symbol vÃ  xÃ¡c Ä‘á»‹nh symbol cá»§a Ä‘á»‘i thá»§ (op_symbol).
 *
 * Äáº§u vÃ o:
 *   - _level: má»©c Ä‘á»™ bot
 *   - _symbol: kÃ½ hiá»‡u cá»§a bot ('X' hoáº·c 'O')
 *
 * Äáº§u ra:
 *   - KhÃ´ng cÃ³
 *
 * TÃ¡c dá»¥ng phá»¥:
 *   - GÃ¡n giÃ¡ trá»‹ cho cÃ¡c biáº¿n thÃ nh viÃªn level, symbol, op_symbol
 *
 * NOTE:
 *   - op_symbol Ä‘Æ°á»£c suy ra tá»« symbol:
 *       + náº¿u bot lÃ  'O' thÃ¬ Ä‘á»‘i thá»§ lÃ  'X'
 *       + ngÆ°á»£c láº¡i lÃ  'O'
 */
Bot::Bot(const BotLevel& _level, const char& _symbol)
    : level(_level), symbol(_symbol), op_symbol((symbol == 'O') ? 'X' : 'O') {
        
}

/**
 * MÃ´ táº£:
 *   Destructor áº£o cá»§a Bot.
 *   Äáº£m báº£o khi delete thÃ´ng qua con trá» base sáº½ gá»i Ä‘Ãºng destructor lá»›p con.
 *
 * Äáº§u vÃ o:
 *   - KhÃ´ng cÃ³
 *
 * Äáº§u ra:
 *   - KhÃ´ng cÃ³
 *
 * TÃ¡c dá»¥ng phá»¥:
 *   - CÃ³ thá»ƒ Ä‘Æ°á»£c override á»Ÿ lá»›p con Ä‘á»ƒ giáº£i phÃ³ng tÃ i nguyÃªn náº¿u cáº§n
 */
Bot::~Bot() {
}