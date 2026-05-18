/**
 * Terminal Interaction cpp implementation
 *
 */

#include "interaction.h"

/* ---------- Importing ---------- */

#include <chrono>
#include <cctype>
#include <format>
#include <iostream>
#include <thread>
#include <string>

#include "../utils/logger.h"

/* ---------- Definitions ---------- */

TerminalInteraction::TerminalInteraction() {
}

/**
 * MÃ´ táº£: Destructor cá»§a TerminalInteraction.
 * Äáº§u vÃ o: KhÃ´ng.
 * Äáº§u ra: KhÃ´ng.
 * TÃ¡c dá»¥ng phá»¥: KhÃ´ng.
 */
TerminalInteraction::~TerminalInteraction() {
}

/**
 * MÃ´ táº£: Khá»Ÿi táº¡o interaction (thiáº¿t láº­p nguá»“n input).
 * Äáº§u vÃ o: config - cáº¥u hÃ¬nh runtime.
 * Äáº§u ra: KhÃ´ng.
 * TÃ¡c dá»¥ng phá»¥: CÃ³ thá»ƒ redirect std::cin sang file input.
 */
void TerminalInteraction::init(const RunConfig& config) {
    initInteraction(config);
}

/**
 * MÃ´ táº£: Thiáº¿t láº­p nguá»“n input cho chÆ°Æ¡ng trÃ¬nh (console hoáº·c file).
 * Äáº§u vÃ o: config - cáº¥u hÃ¬nh runtime.
 * Äáº§u ra: KhÃ´ng.
 * TÃ¡c dá»¥ng phá»¥:
 *   - Redirect std::cin sang file náº¿u cháº¡y non-interactive.
 *   - Ghi log tráº¡ng thÃ¡i.
 * NOTE: Náº¿u file khÃ´ng má»Ÿ Ä‘Æ°á»£c, sáº½ fallback vá» console.
 */
void TerminalInteraction::initInteraction(const RunConfig& config) {
    cin_backup = nullptr;

    if (!config.interactive && !config.input_file.empty()) {
        global_file_in.open(config.input_file);
        if (global_file_in.is_open()) {
            cin_backup = std::cin.rdbuf();
            std::cin.rdbuf(global_file_in.rdbuf());

            Logger::log(std::format("redirected cin to: {}", config.input_file));
        } else {
            Logger::log("failed to open input file, using console.", Logger::Level::ERROR);
        }
    }
}

/**
 * MÃ´ táº£: KhÃ´i phá»¥c láº¡i nguá»“n input ban Ä‘áº§u vÃ  Ä‘Ã³ng file náº¿u cÃ³.
 * Äáº§u vÃ o: KhÃ´ng.
 * Äáº§u ra: KhÃ´ng.
 * TÃ¡c dá»¥ng phá»¥:
 *   - Reset std::cin vá» buffer gá»‘c.
 *   - ÄÃ³ng file input.
 */
void TerminalInteraction::closeInteraction() {
    if (cin_backup) {
        std::cin.rdbuf(cin_backup);
        Logger::log("fallback using 'std::cin' input stream.");
    }

    if (global_file_in.is_open()) {
        global_file_in.close();
    }
}

/**
 * MÃ´ táº£: Kiá»ƒm tra chuá»—i input cÃ³ há»£p lá»‡ (chá»‰ chá»©a kÃ½ tá»± sá»‘) hay khÃ´ng.
 * Äáº§u vÃ o: input - chuá»—i nháº­p tá»« ngÆ°á»i dÃ¹ng.
 * Äáº§u ra: true náº¿u há»£p lá»‡, false náº¿u chá»©a kÃ½ tá»± khÃ´ng pháº£i sá»‘ hoáº·c rá»—ng.
 * TÃ¡c dá»¥ng phá»¥: KhÃ´ng.
 * Hoan thien:
 *   - BÆ°á»›c 1: Kiá»ƒm tra chuá»—i rá»—ng.
 *   - BÆ°á»›c 2: Duyá»‡t tá»«ng kÃ½ tá»± vÃ  kiá»ƒm tra cÃ³ pháº£i sá»‘.
 *   - TrÆ°á»ng há»£p biÃªn: input rá»—ng hoáº·c chá»©a kÃ½ tá»± Ä‘áº·c biá»‡t.
 */
bool TerminalInteraction::validateInput(const std::string& input) {
    if (input.empty()){
        return false;
    }
    for ( char c : input){
        if (!std::isdigit(static_cast<unsigned char>(c))){
            return false;
        }
    }
    return true;
}

/**
 * MÃ´ táº£: Äá»c input tá»« luá»“ng std::cin vÃ  chuyá»ƒn sang sá»‘ nguyÃªn.
 * Äáº§u vÃ o: val - con trá» lÆ°u giÃ¡ trá»‹ Ä‘á»c Ä‘Æ°á»£c.
 * Äáº§u ra: true náº¿u Ä‘á»c vÃ  chuyá»ƒn Ä‘á»•i thÃ nh cÃ´ng, false náº¿u lá»—i.
 * TÃ¡c dá»¥ng phá»¥: Ghi log khi input khÃ´ng há»£p lá»‡.
 * Hoan thien:
 *   - BÆ°á»›c 1: Äá»c chuá»—i tá»« std::cin.
 *   - BÆ°á»›c 2: Kiá»ƒm tra há»£p lá»‡ báº±ng validateInput.
 *   - BÆ°á»›c 3: Chuyá»ƒn sang sá»‘ báº±ng stoi.
 *   - TrÆ°á»ng há»£p biÃªn: input khÃ´ng pháº£i sá»‘ hoáº·c lá»—i chuyá»ƒn Ä‘á»•i.
 */
bool TerminalInteraction::getInput(int* val) {
    // Hoan thien: Äá»c dá»¯ liá»‡u dáº¡ng chuá»—i tá»« std::cin
    // Hoan thien: Validate input
    // Hoan thien: Chuyá»ƒn Ä‘á»•i sang int vÃ  gÃ¡n vÃ o *val
    // Hoan thien: Xá»­ lÃ½ exception náº¿u cÃ³
    if (val == nullptr) {
        return false;
    }

    std::string input;
    if (!std::getline(std::cin, input)) {
        Logger::log("failed to read input.", Logger::Level::ERROR);
        return false;
    }

    if ( !TerminalInteraction::validateInput(input)){
        Logger::log(std::format("invalid numeric input: {}", input), Logger::Level::ERROR);
        return false;
    }
    try{
        *val = std::stoi(input);
    }
    catch (const std::exception& e){
        Logger::log(std::format("failed to convert input: {}", e.what()), Logger::Level::ERROR);
        return false;
    }
    return true;
}

/**
 * MÃ´ táº£: Táº¡m dá»«ng chÆ°Æ¡ng trÃ¬nh (chá» ngÆ°á»i dÃ¹ng hoáº·c delay theo thá»i gian).
 * Äáº§u vÃ o: timeout - thá»i gian chá» (ms), náº¿u = 0 thÃ¬ chá» input.
 * Äáº§u ra: KhÃ´ng.
 * TÃ¡c dá»¥ng phá»¥: LÃ m cháº­m luá»“ng thá»±c thi.
 * Hoan thien:
 *   - BÆ°á»›c 1: Náº¿u timeout = 0, chá» ngÆ°á»i dÃ¹ng nháº¥n Enter.
 *   - BÆ°á»›c 2: Náº¿u timeout > 0, sleep trong khoáº£ng thá»i gian tÆ°Æ¡ng á»©ng.
 *   - TrÆ°á»ng há»£p biÃªn: buffer input cÃ²n dá»¯ liá»‡u.
 */
void TerminalInteraction::pause(int timeout) {
    // Hoan thien: Xá»­ lÃ½ pause theo cháº¿ Ä‘á»™ interactive hoáº·c delay
    if (timeout == 0){
        std::cout << "Press Enter to continue...";
        std::string input;
        std::getline(std::cin, input);
        return;
    }
    if (timeout > 0){
        std::this_thread::sleep_for(std::chrono::milliseconds(timeout));
        return;
    }
}

/**
 * MÃ´ táº£: Nháº­n input kÃ­ch thÆ°á»›c bÃ n cá» tá»« ngÆ°á»i dÃ¹ng.
 * Äáº§u vÃ o: size - con trá» lÆ°u kÃ­ch thÆ°á»›c bÃ n cá».
 * Äáº§u ra: true náº¿u há»£p lá»‡, false náº¿u khÃ´ng há»£p lá»‡.
 * TÃ¡c dá»¥ng phá»¥: Ghi log náº¿u input sai.
 * Hoan thien:
 *   - BÆ°á»›c 1: Gá»i getInput Ä‘á»ƒ Ä‘á»c giÃ¡ trá»‹.
 *   - BÆ°á»›c 2: Kiá»ƒm tra náº±m trong [BOARD_N_MIN, BOARD_N_MAX].
 *   - TrÆ°á»ng há»£p biÃªn: giÃ¡ trá»‹ ngoÃ i pháº¡m vi.
 */
bool TerminalInteraction::selectSize(int* size) {
    // Hoan thien: Äá»c input size
    // Hoan thien: Validate range há»£p lá»‡
    if (size == nullptr){
        return false;
    }
    if (!(TerminalInteraction::getInput(size))){
        Logger::log("invalid board size input.", Logger::Level::ERROR);
        return false;
    }
    if ( *size < BOARD_N_MIN || *size > BOARD_N_MAX){
        Logger::log("board size out of range.", Logger::Level::ERROR);
        return false;
    }
    return true;
}


/**
 * MÃ´ táº£: Nháº­n input Ä‘iá»u kiá»‡n tháº¯ng (goal).
 * Äáº§u vÃ o: goal - con trá» lÆ°u giÃ¡ trá»‹ goal, size - kÃ­ch thÆ°á»›c bÃ n cá».
 * Äáº§u ra: true náº¿u há»£p lá»‡, false náº¿u khÃ´ng.
 * TÃ¡c dá»¥ng phá»¥: Ghi log náº¿u sai.
 * Hoan thien:
 *   - BÆ°á»›c 1: Äá»c input goal.
 *   - BÆ°á»›c 2: Kiá»ƒm tra goal >= 3 vÃ  <= size.
 *   - TrÆ°á»ng há»£p biÃªn: goal khÃ´ng há»£p lá»‡.
 */
bool TerminalInteraction::selectGoal(int* goal, const int size) {
    if (goal == nullptr){
        return false;
    }
    if (!TerminalInteraction::getInput(goal)){
        Logger::log("invalid goal input.", Logger::Level::ERROR);
        return false;
    }
    if (*goal > size || *goal < 3){
        Logger::log("goal input out of range.", Logger::Level::ERROR);
        return false;
    }
    return true;
}

/**
 * MÃ´ táº£: Nháº­n input cháº¿ Ä‘á»™ chÆ¡i (PVP, PVE, EVE).
 * Äáº§u vÃ o: mode - con trá» lÆ°u GameMode.
 * Äáº§u ra: true náº¿u há»£p lá»‡, false náº¿u khÃ´ng.
 * TÃ¡c dá»¥ng phá»¥: Ghi log náº¿u sai.
 * Hoan thien:
 *   - BÆ°á»›c 1: Äá»c input sá»‘.
 *   - BÆ°á»›c 2: Map sang enum GameMode.
 *   - TrÆ°á»ng há»£p biÃªn: giÃ¡ trá»‹ ngoÃ i [1,3].
 */
bool TerminalInteraction::selectGameMode(GameMode* mode) {
    // Hoan thien: Äá»c input mode
    // Hoan thien: Mapping sang enum tÆ°Æ¡ng á»©ng
    if (mode == nullptr) {
        return false;
    }

    int selectedMode = 0;
    if (!TerminalInteraction::getInput(&selectedMode)) {
        Logger::log("invalid game mode input.", Logger::Level::ERROR);
        return false;
    }

    switch (selectedMode) {
        case 1:
            *mode = GameMode::PVP;
            return true;
        case 2:
            *mode = GameMode::PVE;
            return true;
        case 3:
            *mode = GameMode::EVE;
            return true;
        default:
            *mode = GameMode::INVALID_MODE;
            Logger::log("game mode out of range.", Logger::Level::ERROR);
            return false;
    }
}

/**
 * MÃ´ táº£: Nháº­n input level cho bot.
 * Äáº§u vÃ o: levels - máº£ng BotLevel, index - vá»‹ trÃ­ cáº§n gÃ¡n.
 * Äáº§u ra: true náº¿u há»£p lá»‡, false náº¿u khÃ´ng.
 * TÃ¡c dá»¥ng phá»¥: Ghi log náº¿u sai.
 * Hoan thien:
 *   - BÆ°á»›c 1: Äá»c input level.
 *   - BÆ°á»›c 2: Kiá»ƒm tra index há»£p lá»‡ (0 hoáº·c 1).
 *   - BÆ°á»›c 3: Map sang enum BotLevel.
 *   - TrÆ°á»ng há»£p biÃªn: index ngoÃ i pháº¡m vi hoáº·c level sai.
 */
bool TerminalInteraction::selectBotLevel(BotLevel* levels, const int index) {
    // Hoan thien: Äá»c input bot level
    // Hoan thien: Validate index
    // Hoan thien: Mapping sang BotLevel
    if (levels == nullptr || index < 0 || index > 1) {
        Logger::log("invalid bot level index.", Logger::Level::ERROR);
        return false;
    }

    int selectedLevel = 0;
    if (!TerminalInteraction::getInput(&selectedLevel)) {
        Logger::log("invalid bot level input.", Logger::Level::ERROR);
        return false;
    }

    switch (selectedLevel) {
        case 1:
            levels[index] = BotLevel::EASY;
            return true;
        case 2:
            levels[index] = BotLevel::MEDIUM;
            return true;
        case 3:
            levels[index] = BotLevel::HARD;
            return true;
        default:
            levels[index] = BotLevel::INVALID_LV;
            Logger::log("bot level out of range.", Logger::Level::ERROR);
            return false;
    }
}

/**
 * MÃ´ táº£: Nháº­n nÆ°á»›c Ä‘i cá»§a ngÆ°á»i chÆ¡i (row, col).
 * Äáº§u vÃ o: row, col - con trá» lÆ°u tá»a Ä‘á»™.
 * Äáº§u ra: true náº¿u Ä‘á»c thÃ nh cÃ´ng, false náº¿u lá»—i.
 * TÃ¡c dá»¥ng phá»¥: KhÃ´ng.
 * Hoan thien:
 *   - BÆ°á»›c 1: Gá»i getInput cho row.
 *   - BÆ°á»›c 2: Gá»i getInput cho col.
 *   - TrÆ°á»ng há»£p biÃªn: input khÃ´ng há»£p lá»‡.
 */
bool TerminalInteraction::getPlayerMove(int* row, int* col) {
    // Hoan thien: Äá»c row vÃ  col
    if (row == nullptr || col == nullptr) {
        return false;
    }

    if (!TerminalInteraction::getInput(row)) {
        Logger::log("invalid row input.", Logger::Level::ERROR);
        return false;
    }

    if (!TerminalInteraction::getInput(col)) {
        Logger::log("invalid column input.", Logger::Level::ERROR);
        return false;
    }

    return true;
}

/**
 * MÃ´ táº£: ÄÃ³ng interaction vÃ  giáº£i phÃ³ng tÃ i nguyÃªn liÃªn quan.
 * Äáº§u vÃ o: KhÃ´ng.
 * Äáº§u ra: KhÃ´ng.
 * TÃ¡c dá»¥ng phá»¥:
 *   - KhÃ´i phá»¥c std::cin náº¿u Ä‘Ã£ bá»‹ redirect.
 *   - ÄÃ³ng file input náº¿u Ä‘ang má»Ÿ.
 */
void TerminalInteraction::close() {
    closeInteraction();
}
