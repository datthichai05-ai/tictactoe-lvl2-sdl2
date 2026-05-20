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

TerminalInteraction::~TerminalInteraction() {
}

void TerminalInteraction::init(const RunConfig& config) {
    initInteraction(config);
}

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

void TerminalInteraction::closeInteraction() {
    if (cin_backup) {
        std::cin.rdbuf(cin_backup);
        Logger::log("fallback using 'std::cin' input stream.");
    }

    if (global_file_in.is_open()) {
        global_file_in.close();
    }
}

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

bool TerminalInteraction::getInput(int* val) {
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


void TerminalInteraction::pause(int timeout) {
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

MainMenuAction TerminalInteraction::selectMainMenu() {
    return MainMenuAction::PLAY;
}

bool TerminalInteraction::selectGameConfig(GameSetup* setup) {
    if (setup == nullptr) {
        return false;
    }

    int selectedSize = 0;
    int selectedGoal = 0;
    int selectedMode = 0;

    if (!TerminalInteraction::getInput(&selectedSize)) {
        Logger::log("invalid board size input.", Logger::Level::ERROR);
        return false;
    }

    if (!TerminalInteraction::getInput(&selectedGoal)) {
        Logger::log("invalid goal input.", Logger::Level::ERROR);
        return false;
    }

    if (!TerminalInteraction::getInput(&selectedMode)) {
        Logger::log("invalid game mode input.", Logger::Level::ERROR);
        return false;
    }

    if (selectedSize < BOARD_N_MIN || selectedSize > BOARD_N_MAX) {
        setup->size = selectedSize;
        Logger::log("board size out of range.", Logger::Level::ERROR);
        return false;
    }

    if (selectedGoal < 3 || selectedGoal > selectedSize) {
        setup->size = selectedSize;
        setup->goal = selectedGoal;
        Logger::log("goal input out of range.", Logger::Level::ERROR);
        return false;
    }

    switch (selectedMode) {
        case 1:
            setup->mode = GameMode::PVP;
            break;
        case 2:
            setup->mode = GameMode::PVE;
            break;
        case 3:
            setup->mode = GameMode::EVE;
            break;
        default:
            setup->mode = GameMode::INVALID_MODE;
            Logger::log("game mode out of range.", Logger::Level::ERROR);
            return false;
    }

    setup->size = selectedSize;
    setup->goal = selectedGoal;
    return true;
}

bool TerminalInteraction::selectSize(int* size) {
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


bool TerminalInteraction::selectGameMode(GameMode* mode) {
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

bool TerminalInteraction::selectBotLevel(BotLevel* levels, const int index) {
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


bool TerminalInteraction::getPlayerMove(int* row, int* col) {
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


void TerminalInteraction::close() {
    closeInteraction();
}
