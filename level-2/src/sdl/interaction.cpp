/**
 * SDL Interaction cpp implementation
 */

#include "interaction.h"

/* ---------- Importing ---------- */

#include <algorithm>
#include <string>

#include "../game/setup.h"

/* ---------- Definitions ---------- */

namespace {
bool isDigitKey(SDL_Keycode key) {
    return (key >= SDLK_0 && key <= SDLK_9) || (key >= SDLK_KP_0 && key <= SDLK_KP_9);
}

int digitFromKey(SDL_Keycode key) {
    if (key >= SDLK_0 && key <= SDLK_9) {
        return static_cast<int>(key - SDLK_0);
    }
    return static_cast<int>(key - SDLK_KP_0);
}
}  // namespace

bool SDLInteraction::waitForQuit(SDL_Event& e) {
    if (e.type == SDL_QUIT) {
        throw QuitException();
    }
    return false;
}

bool SDLInteraction::readNumber(int* value) {
    if (!value) {
        return false;
    }

    std::string buffer;
    SDL_Event event;

    while (true) {
        if (!SDL_WaitEvent(&event)) {
            continue;
        }

        waitForQuit(event);

        switch (event.type) {
            case SDL_MOUSEMOTION:
                mouseX = event.motion.x;
                mouseY = event.motion.y;
                break;

            case SDL_KEYDOWN: {
                const SDL_Keycode key = event.key.keysym.sym;
                if (isDigitKey(key) && buffer.size() < 3) {
                    buffer.push_back(static_cast<char>('0' + digitFromKey(key)));
                } else if (key == SDLK_BACKSPACE && !buffer.empty()) {
                    buffer.pop_back();
                } else if (key == SDLK_RETURN || key == SDLK_KP_ENTER || key == SDLK_SPACE) {
                    if (!buffer.empty()) {
                        *value = std::stoi(buffer);
                        return true;
                    }
                } else if (key == SDLK_ESCAPE) {
                    throw QuitException();
                }
                break;
            }

            default:
                break;
        }
    }
}

SDL_Rect SDLInteraction::boardRect() const {
    const int usableW = std::max(1, screenWidth - 2 * boardPadding);
    const int usableH = std::max(1, screenHeight - 2 * boardPadding);
    const int side = std::min(usableW, usableH);
    return {
        (screenWidth - side) / 2,
        (screenHeight - side) / 2,
        side,
        side,
    };
}

SDL_Rect SDLInteraction::menuButtonRect(int index) const {
    const int menuButtonWidth = std::clamp(screenWidth * 7 / 20, 220, 360);
    const int menuButtonHeight = std::clamp(screenHeight / 13, 46, 68);
    const int buttonX = (screenWidth - menuButtonWidth) / 2;
    const int spacing = std::max(14, menuButtonHeight / 3);
    const int totalHeight = menuButtonHeight * 3 + spacing * 2;
    const int firstButtonY = std::min(
        screenHeight - totalHeight - std::max(24, screenHeight / 16),
        std::max(screenHeight / 2 - menuButtonHeight / 2, screenHeight / 3));

    return {
        buttonX,
        firstButtonY + index * (menuButtonHeight + spacing),
        menuButtonWidth,
        menuButtonHeight,
    };
}

SDL_Rect SDLInteraction::pauseButtonRect() const {
    const int size = std::clamp(screenWidth / 18, 34, 48);
    const int margin = std::max(16, screenWidth / 40);
    return {screenWidth - size - margin, margin, size, size};
}

SDL_Rect SDLInteraction::pauseMenuButtonRect(int index) const {
    const int buttonW = std::clamp(screenWidth * 2 / 5, 220, 360);
    const int buttonH = std::clamp(screenHeight / 13, 46, 68);
    const int spacing = std::max(14, buttonH / 3);
    const int totalH = buttonH * 3 + spacing * 2;
    const int firstY = (screenHeight - totalH) / 2;
    return {(screenWidth - buttonW) / 2, firstY + index * (buttonH + spacing), buttonW, buttonH};
}

SDL_Rect SDLInteraction::settingsBackRect() const {
    const int buttonW = std::clamp(screenWidth / 4, 160, 240);
    const int buttonH = std::clamp(screenHeight / 14, 44, 60);
    return {(screenWidth - buttonW) / 2, screenHeight * 2 / 3 + 75, buttonW, buttonH};
}

SDL_Rect SDLInteraction::settingsSliderRect() const {
    const int sliderW = std::clamp(screenWidth / 2, 280, 460);
    const int sliderH = 12;
    return {(screenWidth - sliderW) / 2, screenHeight / 2 + 8, sliderW, sliderH};
}

bool SDLInteraction::getCellFromMouse(int mouseX, int mouseY, int& row, int& col) const {
    SDL_Rect bounds = boardRect();
    const int cell = std::max(1, bounds.w / std::max(1, currentBoardSize));
    const int boardPixelSize = cell * currentBoardSize;
    const bool mouseOnBoard =
        mouseX >= bounds.x &&
        mouseY >= bounds.y &&
        mouseX < bounds.x + boardPixelSize &&
        mouseY < bounds.y + boardPixelSize;

    if (!mouseOnBoard) {
        return false;
    }

    col = (mouseX - bounds.x) / cell;
    row = (mouseY - bounds.y) / cell;
    return true;
}

SDLInteraction::SDLInteraction() {
}

SDLInteraction::~SDLInteraction() {
}

void SDLInteraction::init(const RunConfig& config) {
    screenWidth = config.screenWidth;
    screenHeight = config.screenHeight;
    boardPadding = config.boardPadding;
    currentBoardSize = BOARD_N_MIN;
    SDL_GetMouseState(&mouseX, &mouseY);
    SDL_FlushEvents(SDL_FIRSTEVENT, SDL_LASTEVENT);
}

void SDLInteraction::pause(int timeout) {
    if (timeout > 0) {
        SDL_Delay(timeout);
        return;
    }

    SDL_Event event;
    while (true) {
        if (!SDL_WaitEvent(&event)) {
            continue;
        }

        waitForQuit(event);

        switch (event.type) {
            case SDL_MOUSEMOTION:
                mouseX = event.motion.x;
                mouseY = event.motion.y;
                break;

            case SDL_MOUSEBUTTONDOWN:
                mouseX = event.button.x;
                mouseY = event.button.y;
                if (event.button.button == SDL_BUTTON_LEFT) {
                    return;
                }
                break;

            case SDL_KEYDOWN:
                if (event.key.keysym.sym == SDLK_ESCAPE) {
                    throw QuitException();
                }
                return;

            default:
                break;
        }
    }
}

MainMenuAction SDLInteraction::selectMainMenu() {
    SDL_Event event;
    while (true) {
        if (!SDL_WaitEvent(&event)) {
            continue;
        }

        waitForQuit(event);

        switch (event.type) {
            case SDL_MOUSEMOTION:
                mouseX = event.motion.x;
                mouseY = event.motion.y;
                break;

            case SDL_MOUSEBUTTONDOWN:
                mouseX = event.button.x;
                mouseY = event.button.y;
                if (event.button.button == SDL_BUTTON_LEFT) {
                    for (int i = 0; i < 3; ++i) {
                        SDL_Rect rect = menuButtonRect(i);
                        const bool inside =
                            mouseX >= rect.x &&
                            mouseY >= rect.y &&
                            mouseX < rect.x + rect.w &&
                            mouseY < rect.y + rect.h;
                        if (!inside) {
                            continue;
                        }

                        if (i == 0) return MainMenuAction::PLAY;
                        if (i == 1) return MainMenuAction::SETTINGS;
                        return MainMenuAction::EXIT;
                    }
                }
                break;

            case SDL_KEYDOWN: {
                const SDL_Keycode key = event.key.keysym.sym;
                if (key == SDLK_1 || key == SDLK_p) {
                    return MainMenuAction::PLAY;
                }
                if (key == SDLK_2 || key == SDLK_s) {
                    return MainMenuAction::SETTINGS;
                }
                if (key == SDLK_3 || key == SDLK_ESCAPE || key == SDLK_e) {
                    return MainMenuAction::EXIT;
                }
                break;
            }

            default:
                break;
        }
    }
}

SettingsAction SDLInteraction::handleSettingsInput(int* volume) {
    if (!volume) {
        return SettingsAction::BACK;
    }

    SDL_Event event;
    while (true) {
        if (!SDL_WaitEvent(&event)) {
            continue;
        }

        waitForQuit(event);

        switch (event.type) {
            case SDL_MOUSEMOTION:
                mouseX = event.motion.x;
                mouseY = event.motion.y;
                break;

            case SDL_MOUSEBUTTONDOWN: {
                mouseX = event.button.x;
                mouseY = event.button.y;
                if (event.button.button != SDL_BUTTON_LEFT) {
                    break;
                }

                SDL_Rect back = settingsBackRect();
                if (mouseX >= back.x && mouseY >= back.y && mouseX < back.x + back.w && mouseY < back.y + back.h) {
                    return SettingsAction::BACK;
                }

                SDL_Rect slider = settingsSliderRect();
                const bool onSlider =
                    mouseX >= slider.x &&
                    mouseY >= slider.y - 18 &&
                    mouseX < slider.x + slider.w &&
                    mouseY < slider.y + slider.h + 18;
                if (onSlider) {
                    *volume = std::clamp((mouseX - slider.x) * 100 / std::max(1, slider.w), 0, 100);
                    return SettingsAction::NONE;
                }
                break;
            }

            case SDL_KEYDOWN: {
                const SDL_Keycode key = event.key.keysym.sym;
                if (key == SDLK_ESCAPE || key == SDLK_RETURN || key == SDLK_KP_ENTER) {
                    return SettingsAction::BACK;
                }
                if (key == SDLK_LEFT || key == SDLK_a) {
                    *volume = std::max(0, *volume - 5);
                    return SettingsAction::NONE;
                }
                if (key == SDLK_RIGHT || key == SDLK_d) {
                    *volume = std::min(100, *volume + 5);
                    return SettingsAction::NONE;
                }
                break;
            }

            default:
                break;
        }
    }
}

PauseAction SDLInteraction::selectPauseMenu() {
    SDL_Event event;
    while (true) {
        if (!SDL_WaitEvent(&event)) {
            continue;
        }

        waitForQuit(event);

        switch (event.type) {
            case SDL_MOUSEMOTION:
                mouseX = event.motion.x;
                mouseY = event.motion.y;
                break;

            case SDL_MOUSEBUTTONDOWN:
                mouseX = event.button.x;
                mouseY = event.button.y;
                if (event.button.button == SDL_BUTTON_LEFT) {
                    for (int i = 0; i < 3; ++i) {
                        SDL_Rect rect = pauseMenuButtonRect(i);
                        if (mouseX >= rect.x && mouseY >= rect.y && mouseX < rect.x + rect.w && mouseY < rect.y + rect.h) {
                            if (i == 0) return PauseAction::RESUME;
                            if (i == 1) return PauseAction::SETTINGS;
                            return PauseAction::EXIT;
                        }
                    }
                }
                break;

            case SDL_KEYDOWN: {
                const SDL_Keycode key = event.key.keysym.sym;
                if (key == SDLK_ESCAPE || key == SDLK_1 || key == SDLK_r) return PauseAction::RESUME;
                if (key == SDLK_2 || key == SDLK_s) return PauseAction::SETTINGS;
                if (key == SDLK_3 || key == SDLK_e) return PauseAction::EXIT;
                break;
            }

            default:
                break;
        }
    }
}

ResultAction SDLInteraction::selectResultAction() {
    const int buttonW = std::clamp(screenWidth * 2 / 5, 220, 360);
    const int buttonH = std::clamp(screenHeight / 13, 46, 68);
    const int spacing = std::max(14, buttonH / 3);
    const int firstY = screenHeight * 2 / 3;
    const int buttonX = (screenWidth - buttonW) / 2;

    SDL_Event event;
    while (true) {
        if (!SDL_WaitEvent(&event)) {
            continue;
        }

        waitForQuit(event);

        switch (event.type) {
            case SDL_MOUSEMOTION:
                mouseX = event.motion.x;
                mouseY = event.motion.y;
                break;

            case SDL_MOUSEBUTTONDOWN:
                mouseX = event.button.x;
                mouseY = event.button.y;
                if (event.button.button == SDL_BUTTON_LEFT) {
                    SDL_Rect replay = {buttonX, firstY, buttonW, buttonH};
                    SDL_Rect menu = {buttonX, firstY + buttonH + spacing, buttonW, buttonH};

                    if (mouseX >= replay.x && mouseY >= replay.y &&
                        mouseX < replay.x + replay.w && mouseY < replay.y + replay.h) {
                        return ResultAction::REPLAY;
                    }
                    if (mouseX >= menu.x && mouseY >= menu.y &&
                        mouseX < menu.x + menu.w && mouseY < menu.y + menu.h) {
                        return ResultAction::EXIT_TO_MENU;
                    }
                }
                break;

            case SDL_KEYDOWN: {
                const SDL_Keycode key = event.key.keysym.sym;
                if (key == SDLK_1 || key == SDLK_r || key == SDLK_RETURN || key == SDLK_KP_ENTER) {
                    return ResultAction::REPLAY;
                }
                if (key == SDLK_2 || key == SDLK_m || key == SDLK_ESCAPE) {
                    return ResultAction::EXIT_TO_MENU;
                }
                break;
            }

            default:
                break;
        }
    }
}

void SDLInteraction::pumpEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        waitForQuit(event);
        if (event.type == SDL_MOUSEMOTION) {
            mouseX = event.motion.x;
            mouseY = event.motion.y;
        } else if (event.type == SDL_MOUSEBUTTONDOWN) {
            mouseX = event.button.x;
            mouseY = event.button.y;
        }
    }
}

bool SDLInteraction::handleGameConfigInput(GameSetup* setup, int* selectedField, bool* confirmed) {
    if (!setup || !selectedField || !confirmed) {
        return false;
    }

    *confirmed = false;
    SDL_Event event;

    while (true) {
        if (!SDL_WaitEvent(&event)) {
            continue;
        }

        waitForQuit(event);

        switch (event.type) {
            case SDL_MOUSEMOTION:
                mouseX = event.motion.x;
                mouseY = event.motion.y;
                break;

            case SDL_KEYDOWN: {
                const SDL_Keycode key = event.key.keysym.sym;
                if (key == SDLK_ESCAPE) {
                    throw QuitException();
                }
                if (key == SDLK_UP || key == SDLK_w) {
                    *selectedField = (*selectedField + 3) % 4;
                    return true;
                }
                if (key == SDLK_DOWN || key == SDLK_s || key == SDLK_TAB) {
                    *selectedField = (*selectedField + 1) % 4;
                    return true;
                }

                const int delta = (key == SDLK_LEFT || key == SDLK_a) ? -1 :
                                  (key == SDLK_RIGHT || key == SDLK_d) ? 1 : 0;
                if (delta != 0) {
                    if (*selectedField == 0) {
                        setup->size = std::clamp(setup->size + delta, BOARD_N_MIN, BOARD_N_MAX);
                        setup->goal = std::clamp(setup->goal, 3, setup->size);
                    } else if (*selectedField == 1) {
                        setup->goal = std::clamp(setup->goal + delta, 3, setup->size);
                    } else if (*selectedField == 2) {
                        int mode = static_cast<int>(setup->mode);
                        mode = (mode + delta + 3) % 3;
                        setup->mode = static_cast<GameMode>(mode);
                    } else {
                        int endRule = static_cast<int>(setup->endRule);
                        endRule = (endRule + delta + 3) % 3;
                        setup->endRule = static_cast<EndRule>(endRule);
                    }
                    return true;
                }

                if (key == SDLK_RETURN || key == SDLK_KP_ENTER || key == SDLK_SPACE) {
                    *confirmed = true;
                    currentBoardSize = setup->size;
                    return true;
                }
                break;
            }

            case SDL_MOUSEBUTTONDOWN: {
                mouseX = event.button.x;
                mouseY = event.button.y;
                if (event.button.button != SDL_BUTTON_LEFT) {
                    break;
                }

                const int panelWidth = std::min(screenWidth * 4 / 5, 720);
                const int panelHeight = std::min(screenHeight * 3 / 4, 560);
                const int panelX = (screenWidth - panelWidth) / 2;
                const int panelY = (screenHeight - panelHeight) / 2;
                const int rowW = panelWidth * 2 / 3;
                const int left = panelX + (panelWidth - rowW) / 2;
                const int rowH = std::max(40, panelHeight / 12);
                int y = panelY + panelHeight / 7 + 40 + rowH;
                const int gap = std::max(10, panelHeight / 40);

                for (int field = 0; field < 4; ++field) {
                    SDL_Rect rowRect = {left, y + field * (rowH + gap), rowW, rowH};
                    if (mouseX >= rowRect.x && mouseY >= rowRect.y && mouseX < rowRect.x + rowRect.w && mouseY < rowRect.y + rowRect.h) {
                        *selectedField = field;
                        const int midpoint = rowRect.x + rowRect.w / 2;
                        const int delta = mouseX < midpoint ? -1 : 1;
                        if (field == 0) {
                            setup->size = std::clamp(setup->size + delta, BOARD_N_MIN, BOARD_N_MAX);
                            setup->goal = std::clamp(setup->goal, 3, setup->size);
                        } else if (field == 1) {
                            setup->goal = std::clamp(setup->goal + delta, 3, setup->size);
                        } else if (field == 2) {
                            int mode = static_cast<int>(setup->mode);
                            mode = (mode + delta + 3) % 3;
                            setup->mode = static_cast<GameMode>(mode);
                        } else {
                            int endRule = static_cast<int>(setup->endRule);
                            endRule = (endRule + delta + 3) % 3;
                            setup->endRule = static_cast<EndRule>(endRule);
                        }
                        return true;
                    }
                }

                SDL_Rect confirmRect = {
                    left + rowW / 4,
                    panelY + panelHeight - rowH * 2 - 50,
                    rowW / 2,
                    rowH,
                };
                if (mouseX >= confirmRect.x && mouseY >= confirmRect.y &&
                    mouseX < confirmRect.x + confirmRect.w && mouseY < confirmRect.y + confirmRect.h) {
                    *confirmed = true;
                    currentBoardSize = setup->size;
                    return true;
                }
                break;
            }

            default:
                break;
        }
    }
}

bool SDLInteraction::handleBotConfigInput(GameSetup* setup, int* selectedField, bool* confirmed) {
    if (!setup || !selectedField || !confirmed) {
        return false;
    }

    *confirmed = false;
    const int botCount = setup->mode == GameMode::EVE ? 2 : 1;
    SDL_Event event;

    auto adjustLevel = [&](int field, int delta) {
        const int levelIndex = setup->mode == GameMode::PVE ? 1 : field;
        int level = static_cast<int>(setup->levels[levelIndex]);
        if (level < 0 || level > 2) {
            level = 0;
        }
        level = (level + delta + 3) % 3;
        setup->levels[levelIndex] = static_cast<BotLevel>(level);
    };

    while (true) {
        if (!SDL_WaitEvent(&event)) {
            continue;
        }

        waitForQuit(event);

        switch (event.type) {
            case SDL_MOUSEMOTION:
                mouseX = event.motion.x;
                mouseY = event.motion.y;
                break;

            case SDL_KEYDOWN: {
                const SDL_Keycode key = event.key.keysym.sym;
                if (key == SDLK_ESCAPE) {
                    throw QuitException();
                }
                if (key == SDLK_UP || key == SDLK_w) {
                    *selectedField = (*selectedField + botCount - 1) % botCount;
                    return true;
                }
                if (key == SDLK_DOWN || key == SDLK_s || key == SDLK_TAB) {
                    *selectedField = (*selectedField + 1) % botCount;
                    return true;
                }
                const int delta = (key == SDLK_LEFT || key == SDLK_a) ? -1 :
                                  (key == SDLK_RIGHT || key == SDLK_d) ? 1 : 0;
                if (delta != 0) {
                    adjustLevel(*selectedField, delta);
                    return true;
                }
                if (key == SDLK_RETURN || key == SDLK_KP_ENTER || key == SDLK_SPACE) {
                    *confirmed = true;
                    return true;
                }
                break;
            }

            case SDL_MOUSEBUTTONDOWN: {
                mouseX = event.button.x;
                mouseY = event.button.y;
                if (event.button.button != SDL_BUTTON_LEFT) {
                    break;
                }

                const int panelWidth = std::min(screenWidth * 4 / 5, 720);
                const int panelHeight = std::min(screenHeight * 3 / 4, 560);
                const int panelX = (screenWidth - panelWidth) / 2;
                const int panelY = (screenHeight - panelHeight) / 2;
                const int rowW = panelWidth * 2 / 3;
                const int left = panelX + (panelWidth - rowW) / 2;
                const int rowH = std::max(44, panelHeight / 10);
                const int gap = std::max(12, panelHeight / 24);
                const int firstRowY = panelY + panelHeight / 7 + 40 + rowH;

                for (int field = 0; field < botCount; ++field) {
                    SDL_Rect rowRect = {left, firstRowY + field * (rowH + gap), rowW, rowH};
                    if (mouseX >= rowRect.x && mouseY >= rowRect.y &&
                        mouseX < rowRect.x + rowRect.w && mouseY < rowRect.y + rowRect.h) {
                        *selectedField = field;
                        adjustLevel(field, mouseX < rowRect.x + rowRect.w / 2 ? -1 : 1);
                        return true;
                    }
                }

                SDL_Rect confirmRect = {
                    left + rowW / 4,
                    panelY + panelHeight - rowH * 2 - 50,
                    rowW / 2,
                    rowH,
                };
                if (mouseX >= confirmRect.x && mouseY >= confirmRect.y &&
                    mouseX < confirmRect.x + confirmRect.w && mouseY < confirmRect.y + confirmRect.h) {
                    *confirmed = true;
                    return true;
                }
                break;
            }

            default:
                break;
        }
    }
}

bool SDLInteraction::selectGameConfig(GameSetup* setup) {
    if (!setup) {
        return false;
    }

    int selectedSize = 0;
    int selectedGoal = 0;
    int selectedMode = 0;

    if (!readNumber(&selectedSize) || !readNumber(&selectedGoal) || !readNumber(&selectedMode)) {
        return false;
    }

    if (selectedSize < BOARD_N_MIN || selectedSize > BOARD_N_MAX) {
        setup->size = selectedSize;
        return false;
    }

    if (selectedGoal < 3 || selectedGoal > selectedSize) {
        setup->size = selectedSize;
        setup->goal = selectedGoal;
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
            return false;
    }

    setup->size = selectedSize;
    setup->goal = selectedGoal;
    currentBoardSize = selectedSize;
    return true;
}

bool SDLInteraction::selectSize(int* size) {
    int selectedSize = 0;
    if (!readNumber(&selectedSize)) {
        return false;
    }

    if (selectedSize < BOARD_N_MIN || selectedSize > BOARD_N_MAX) {
        if (size) {
            *size = selectedSize;
        }
        return false;
    }

    *size = selectedSize;
    currentBoardSize = selectedSize;
    return true;
}

bool SDLInteraction::selectGoal(int* goal, const int size) {
    int selectedGoal = 0;
    if (!readNumber(&selectedGoal)) {
        return false;
    }

    if (selectedGoal < 3 || selectedGoal > size) {
        if (goal) {
            *goal = selectedGoal;
        }
        return false;
    }

    *goal = selectedGoal;
    return true;
}

bool SDLInteraction::selectGameMode(GameMode* mode) {
    int selectedMode = 0;
    if (!readNumber(&selectedMode)) {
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
            return false;
    }
}

bool SDLInteraction::selectBotLevel(BotLevel* levels, const int index) {
    if (!levels || index < 0 || index > 1) {
        return false;
    }

    int selectedLevel = 0;
    if (!readNumber(&selectedLevel)) {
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
            return false;
    }
}

bool SDLInteraction::getPlayerMove(int* row, int* col) {
    if (!row || !col) {
        return false;
    }

    SDL_Event event;
    while (true) {
        if (!SDL_WaitEvent(&event)) {
            continue;
        }

        waitForQuit(event);

        switch (event.type) {
            case SDL_MOUSEMOTION:
                mouseX = event.motion.x;
                mouseY = event.motion.y;
                break;

            case SDL_MOUSEBUTTONDOWN:
                mouseX = event.button.x;
                mouseY = event.button.y;
                if (event.button.button == SDL_BUTTON_LEFT) {
                    SDL_Rect pause = pauseButtonRect();
                    if (mouseX >= pause.x && mouseY >= pause.y &&
                        mouseX < pause.x + pause.w && mouseY < pause.y + pause.h) {
                        *row = PAUSE_MOVE_ROW;
                        *col = PAUSE_MOVE_COL;
                        return true;
                    }

                    if (getCellFromMouse(mouseX, mouseY, *row, *col)) {
                        return true;
                    }
                }
                break;

            case SDL_KEYDOWN:
                if (event.key.keysym.sym == SDLK_ESCAPE) {
                    throw QuitException();
                }
                break;

            default:
                break;
        }
    }
}

void SDLInteraction::close() {
    SDL_StopTextInput();
}
