/**
 * SDL Renderer cpp implementation
 */

#include "renderer.h"

/* ---------- Importing ---------- */

#include <algorithm>
#include <format>
#include <iostream>
#include <string>

#include "../game/setup.h"
#include "../utils/config.h"

/* ---------- Definitions ---------- */

namespace {
constexpr SDL_Color BACKGROUND{24, 26, 32, 255};
constexpr SDL_Color HIGHLIGHT{252, 186, 3, 95};
constexpr SDL_Color WIN_LINE_COLOR{34, 139, 34, 255};
constexpr SDL_Color PANEL_DARK{15, 18, 26, 235};
constexpr SDL_Color TEXT_PRIMARY{245, 247, 250, 255};
constexpr SDL_Color TEXT_MUTED{170, 178, 194, 255};
constexpr SDL_Color ACCENT{252, 186, 3, 255};

const char* selectTypeName(SelectType selectType) {
    switch (selectType) {
        case SelectType::TITLE_UI:
            return "Tic Tac Toe";
        case SelectType::SETTINGS_UI:
            return "Settings";
        case SelectType::GAME_CONFIG_UI:
            return "Configure game";
        case SelectType::SIZE_UI:
            return "Select board size";
        case SelectType::GOAL_UI:
            return "Select winning goal";
        case SelectType::GAME_MODE_UI:
            return "Select game mode";
        case SelectType::BOT_LEVEL_UI:
            return "Select bot level";
        case SelectType::PLAYER_UI:
            return "Select player move";
        case SelectType::MUL_BOT_LEVEL_UI:
            return "Select bot level";
        default:
            return "Invalid selection";
    }
}
}  // namespace

SDLRenderer::SDLRenderer() : I_Renderer() {
}

SDLRenderer::~SDLRenderer() {
    close();
}

void SDLRenderer::init(const RunConfig& config) {
    screenWidth = config.screenWidth;
    screenHeight = config.screenHeight;
    boardPadding = config.boardPadding;

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "SDL_Init failed: " << SDL_GetError() << '\n';
        return;
    }

    if (TTF_Init() != 0) {
        std::cerr << "TTF_Init failed: " << TTF_GetError() << '\n';
    }

    window = SDL_CreateWindow(
        "Tic Tac Toe SDL",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        screenWidth,
        screenHeight,
        SDL_WINDOW_SHOWN);

    if (!window) {
        std::cerr << "SDL_CreateWindow failed: " << SDL_GetError() << '\n';
        return;
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer) {
        renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);
    }

    if (!renderer) {
        std::cerr << "SDL_CreateRenderer failed: " << SDL_GetError() << '\n';
        return;
    }

    if (TTF_WasInit()) {
        uiFont = TTF_OpenFont("assets/fonts/PressStart2P-Regular.ttf", 16);
        if (!uiFont) {
            std::cerr << "TTF_OpenFont failed: " << TTF_GetError() << '\n';
        }
    }

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    if (loadImageLibrary()) {
        menu_bg = loadTexture("assets/images/ui/background/menu_bg.png");
        game_bg = loadTexture("assets/images/ui/background/game_bg.png");
        title_tictactoe = loadTexture("assets/images/ui/title/title_tictactoe.png");
        play_config_panel = loadTexture("assets/images/ui/panels/play_config_panel.png");
        settings_panel = loadTexture("assets/images/ui/panels/settings_panel.png");
        cell_empty = loadTexture("assets/images/ui/board/cell_empty.png");
        cell_hover = loadTexture("assets/images/ui/board/cell_hover.png");
        cell_win = loadTexture("assets/images/ui/board/cell_win.png");
        piece_x = loadTexture("assets/images/ui/pieces/x.png");
        piece_o = loadTexture("assets/images/ui/pieces/o.png");
        button_large_normal = loadTexture("assets/images/ui/buttons/button_large_normal.png");
        button_large_hover = loadTexture("assets/images/ui/buttons/button_large_hover.png");
        button_large_pressed = loadTexture("assets/images/ui/buttons/button_large_pressed.png");
        pause_panel = loadTexture("assets/images/ui/panels/pause_panel.png");
        result_panel = loadTexture("assets/images/ui/panels/result_panel.png");
        x_win = loadTexture("assets/images/ui/result/x_win.png");
        o_win = loadTexture("assets/images/ui/result/o_win.png");
        draw = loadTexture("assets/images/ui/result/draw.png");
    }

    if (audio.init("assets/audio/gameaudio.mp3")) {
        audio.setVolume(80);
        audio.playLoop();
    }

    clearScreen();
    renderPresent();
}

void SDLRenderer::clearScreen() {
    if (!renderer) {
        return;
    }

    SDL_SetRenderDrawColor(renderer, BACKGROUND.r, BACKGROUND.g, BACKGROUND.b, BACKGROUND.a);
    SDL_RenderClear(renderer);
}

void SDLRenderer::renderPresent() {
    if (renderer) {
        SDL_RenderPresent(renderer);
    }
}

bool SDLRenderer::loadImageLibrary() {
    if (imageLibrary && imgLoad) {
        return true;
    }

    imageLibrary = SDL_LoadObject("SDL2_image.dll");
    if (!imageLibrary) {
        std::cerr << "SDL_LoadObject failed for SDL2_image.dll: " << SDL_GetError() << '\n';
        return false;
    }

    imgLoad = reinterpret_cast<ImgLoadFn>(SDL_LoadFunction(imageLibrary, "IMG_Load"));
    imgInit = reinterpret_cast<ImgInitFn>(SDL_LoadFunction(imageLibrary, "IMG_Init"));
    imgQuit = reinterpret_cast<ImgQuitFn>(SDL_LoadFunction(imageLibrary, "IMG_Quit"));
    imgGetError = reinterpret_cast<ImgGetErrorFn>(SDL_LoadFunction(imageLibrary, "IMG_GetError"));

    if (!imgLoad) {
        std::cerr << "SDL_LoadFunction failed for IMG_Load: " << SDL_GetError() << '\n';
        freeImageLibrary();
        return false;
    }

    if (imgInit && (imgInit(IMG_INIT_PNG) & IMG_INIT_PNG) != IMG_INIT_PNG) {
        std::cerr << "IMG_Init failed: " << (imgGetError ? imgGetError() : SDL_GetError()) << '\n';
    }

    return true;
}

void SDLRenderer::freeImageLibrary() {
    if (imgQuit) {
        imgQuit();
    }

    imgLoad = nullptr;
    imgInit = nullptr;
    imgQuit = nullptr;
    imgGetError = nullptr;

    if (imageLibrary) {
        SDL_UnloadObject(imageLibrary);
        imageLibrary = nullptr;
    }
}

SDL_Texture* SDLRenderer::loadTexture(const std::string& path) {
    if (!renderer || !imgLoad) {
        return nullptr;
    }

    SDL_Surface* surface = imgLoad(path.c_str());
    if (!surface) {
        std::cerr << "IMG_Load failed for " << path << ": " << (imgGetError ? imgGetError() : SDL_GetError()) << '\n';
        return nullptr;
    }

    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);

    if (!texture) {
        std::cerr << "SDL_CreateTextureFromSurface failed for " << path << ": " << SDL_GetError() << '\n';
    }

    return texture;
}

void SDLRenderer::renderTexture(SDL_Texture* texture, const SDL_Rect& dest) {
    if (!renderer || !texture) {
        return;
    }

    SDL_RenderCopy(renderer, texture, nullptr, &dest);
}

void SDLRenderer::renderCenteredTexture(SDL_Texture* texture, int centerX, int centerY, int maxWidth, int maxHeight) {
    if (!renderer || !texture) {
        return;
    }

    int width = 0;
    int height = 0;
    if (SDL_QueryTexture(texture, nullptr, nullptr, &width, &height) != 0 || width <= 0 || height <= 0) {
        std::cerr << "SDL_QueryTexture failed: " << SDL_GetError() << '\n';
        return;
    }

    double scale = 1.0;
    if (maxWidth > 0 && width > maxWidth) {
        scale = std::min(scale, static_cast<double>(maxWidth) / width);
    }
    if (maxHeight > 0 && height > maxHeight) {
        scale = std::min(scale, static_cast<double>(maxHeight) / height);
    }

    const int destWidth = std::max(1, static_cast<int>(width * scale));
    const int destHeight = std::max(1, static_cast<int>(height * scale));
    SDL_Rect dest = {
        centerX - destWidth / 2,
        centerY - destHeight / 2,
        destWidth,
        destHeight,
    };
    renderTexture(texture, dest);
}

void SDLRenderer::renderOverlay(int alpha) {
    if (!renderer) {
        return;
    }

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, std::clamp(alpha, 0, 255));
    SDL_Rect overlay = {0, 0, screenWidth, screenHeight};
    SDL_RenderFillRect(renderer, &overlay);
}

void SDLRenderer::renderPauseScreen() {
    if (!renderer) {
        return;
    }

    renderOverlay();

    if (!pause_panel) {
        return;
    }

    int panelWidth = 0;
    int panelHeight = 0;
    if (SDL_QueryTexture(pause_panel, nullptr, nullptr, &panelWidth, &panelHeight) != 0) {
        std::cerr << "SDL_QueryTexture failed for pause_panel: " << SDL_GetError() << '\n';
        return;
    }

    SDL_Rect panelRect = {
        (screenWidth - panelWidth) / 2,
        (screenHeight - panelHeight) / 2,
        panelWidth,
        panelHeight,
    };
    renderTexture(pause_panel, panelRect);

    if (!button_large_normal) {
        return;
    }

    int buttonWidth = 0;
    int buttonHeight = 0;
    if (SDL_QueryTexture(button_large_normal, nullptr, nullptr, &buttonWidth, &buttonHeight) != 0) {
        std::cerr << "SDL_QueryTexture failed for button_large_normal: " << SDL_GetError() << '\n';
        return;
    }

    const int spacing = std::max(12, buttonHeight / 4);
    const int totalButtonHeight = buttonHeight * 3 + spacing * 2;
    const int buttonX = panelRect.x + (panelRect.w - buttonWidth) / 2;
    const int firstButtonY = panelRect.y + (panelRect.h - totalButtonHeight) / 2;

    resumeButton = {
        {buttonX, firstButtonY, buttonWidth, buttonHeight},
        button_large_normal,
        button_large_hover,
        button_large_pressed,
        false,
        false,
    };
    settingsButton = {
        {buttonX, firstButtonY + buttonHeight + spacing, buttonWidth, buttonHeight},
        button_large_normal,
        button_large_hover,
        button_large_pressed,
        false,
        false,
    };
    exitButton = {
        {buttonX, firstButtonY + (buttonHeight + spacing) * 2, buttonWidth, buttonHeight},
        button_large_normal,
        button_large_hover,
        button_large_pressed,
        false,
        false,
    };

    int mouseX = 0;
    int mouseY = 0;
    const bool mouseDown = (SDL_GetMouseState(&mouseX, &mouseY) & SDL_BUTTON(SDL_BUTTON_LEFT)) != 0;

    updateButton(resumeButton, mouseX, mouseY, mouseDown);
    updateButton(settingsButton, mouseX, mouseY, mouseDown);
    updateButton(exitButton, mouseX, mouseY, mouseDown);

    if (mouseDown && !pauseMouseWasDown) {
        if (resumeButton.isHovered) {
            pauseMenuAction = PauseMenuAction::Resume;
            std::cout << "Pause menu: Resume\n";
        } else if (settingsButton.isHovered) {
            pauseMenuAction = PauseMenuAction::Settings;
            std::cout << "Pause menu: Settings\n";
        } else if (exitButton.isHovered) {
            pauseMenuAction = PauseMenuAction::Exit;
            std::cout << "Pause menu: Exit\n";
        }
    }
    pauseMouseWasDown = mouseDown;

    renderButton(resumeButton);
    renderButton(settingsButton);
    renderButton(exitButton);
}

void SDLRenderer::renderResultScreen(int winner) {
    if (!renderer) {
        return;
    }

    renderOverlay();

    if (!result_panel) {
        return;
    }

    int panelWidth = 0;
    int panelHeight = 0;
    if (SDL_QueryTexture(result_panel, nullptr, nullptr, &panelWidth, &panelHeight) != 0) {
        std::cerr << "SDL_QueryTexture failed for result_panel: " << SDL_GetError() << '\n';
        return;
    }

    SDL_Rect panelRect = {
        (screenWidth - panelWidth) / 2,
        (screenHeight - panelHeight) / 2,
        panelWidth,
        panelHeight,
    };
    renderTexture(result_panel, panelRect);

    if (!button_large_normal) {
        return;
    }

    int buttonWidth = 0;
    int buttonHeight = 0;
    if (SDL_QueryTexture(button_large_normal, nullptr, nullptr, &buttonWidth, &buttonHeight) != 0) {
        std::cerr << "SDL_QueryTexture failed for button_large_normal: " << SDL_GetError() << '\n';
        return;
    }

    const int spacing = std::max(12, buttonHeight / 4);
    const int totalButtonHeight = buttonHeight * 2 + spacing;
    const int buttonX = panelRect.x + (panelRect.w - buttonWidth) / 2;
    const int firstButtonY = panelRect.y + panelRect.h - totalButtonHeight - panelRect.h / 5;

    replayButton = {
        {buttonX, firstButtonY, buttonWidth, buttonHeight},
        button_large_normal,
        button_large_hover,
        button_large_pressed,
        false,
        false,
    };
    backToMenuButton = {
        {buttonX, firstButtonY + buttonHeight + spacing, buttonWidth, buttonHeight},
        button_large_normal,
        button_large_hover,
        button_large_pressed,
        false,
        false,
    };

    int mouseX = 0;
    int mouseY = 0;
    const bool mouseDown = (SDL_GetMouseState(&mouseX, &mouseY) & SDL_BUTTON(SDL_BUTTON_LEFT)) != 0;

    updateButton(replayButton, mouseX, mouseY, mouseDown);
    updateButton(backToMenuButton, mouseX, mouseY, mouseDown);

    if (mouseDown && !resultMouseWasDown) {
        if (replayButton.isHovered) {
            resultMenuAction = ResultMenuAction::Replay;
            std::cout << "Result menu: Replay\n";
        } else if (backToMenuButton.isHovered) {
            resultMenuAction = ResultMenuAction::BackToMenu;
            std::cout << "Result menu: Back to Menu\n";
        }
    }
    resultMouseWasDown = mouseDown;

    renderButton(replayButton);
    renderButton(backToMenuButton);

    SDL_Texture* resultText = draw;
    if (winner == 0) {
        resultText = x_win;
    } else if (winner == 1) {
        resultText = o_win;
    }

    int resultWidth = 0;
    int resultHeight = 0;
    if (resultText && SDL_QueryTexture(resultText, nullptr, nullptr, &resultWidth, &resultHeight) == 0) {
        SDL_Rect resultRect = {
            panelRect.x + (panelRect.w - resultWidth) / 2,
            panelRect.y + panelRect.h / 5,
            resultWidth,
            resultHeight,
        };
        renderTexture(resultText, resultRect);
    }
}

void SDLRenderer::showResultScreen(const GameResult& gameResult) {
    if (!renderer) {
        return;
    }

    renderOverlay(150);

    std::string title;
    if (gameResult.winner == DRAW_RESULT) {
        title = "DRAW";
    } else {
        title = std::format("{} WIN", gameResult.winner == 0 ? "X" : "O");
    }

    renderTextCentered(title, screenWidth / 2, screenHeight / 3, ACCENT);

    if (gameResult.winner != DRAW_RESULT) {
        renderTextCentered(
            std::format("PLAYER {}{}", gameResult.winner + 1, gameResult.isBot ? " BOT" : ""),
            screenWidth / 2,
            screenHeight / 3 + 48,
            TEXT_PRIMARY);
    }

    const int buttonW = std::clamp(screenWidth * 2 / 5, 220, 360);
    const int buttonH = std::clamp(screenHeight / 13, 46, 68);
    const int spacing = std::max(14, buttonH / 3);
    const int firstY = screenHeight * 2 / 3;
    const int buttonX = (screenWidth - buttonW) / 2;
    const char* labels[] = {"REPLAY", "EXIT TO MENU"};

    for (int i = 0; i < 2; ++i) {
        SDL_Rect rect = {buttonX, firstY + i * (buttonH + spacing), buttonW, buttonH};
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(renderer, 20, 24, 35, 240);
        SDL_RenderFillRect(renderer, &rect);
        SDL_SetRenderDrawColor(renderer, ACCENT.r, ACCENT.g, ACCENT.b, 220);
        SDL_RenderDrawRect(renderer, &rect);
        renderTextCentered(labels[i], rect.x + rect.w / 2, rect.y + (rect.h - 16) / 2, TEXT_PRIMARY);
    }

    setWindowMessage(title.c_str());
    renderPresent();
}

void SDLRenderer::renderGameConfigScreen() {
    GameSetup setup{};
    setup.size = BOARD_N_MIN;
    setup.goal = 3;
    setup.mode = GameMode::PVP;
    setup.endRule = EndRule::NONE;
    showGameConfigScreen(setup, 0);
}

void SDLRenderer::showGameConfigScreen(const GameSetup& setup, int selectedField) {
    if (!renderer) {
        return;
    }

    if (game_bg) {
        SDL_Rect background = {0, 0, screenWidth, screenHeight};
        renderTexture(game_bg, background);
    } else {
        clearScreen();
    }

    const int panelWidth = std::min(screenWidth * 4 / 5, 720);
    const int panelHeight = std::min(screenHeight * 3 / 4, 560);

    SDL_Rect panelRect = {
        (screenWidth - panelWidth) / 2,
        (screenHeight - panelHeight) / 2,
        panelWidth,
        panelHeight,
    };

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, PANEL_DARK.r, PANEL_DARK.g, PANEL_DARK.b, PANEL_DARK.a);
    SDL_RenderFillRect(renderer, &panelRect);

    if (play_config_panel) {
        renderTexture(play_config_panel, panelRect);
    }

    const int rowW = panelRect.w * 2 / 3;
    const int left = panelRect.x + (panelRect.w - rowW) / 2;
    const int rowH = std::max(40, panelRect.h / 12);
    const int gap = std::max(10, panelRect.h / 40);
    int y = panelRect.y + panelRect.h / 7 + 40;

    renderTextCentered("CONFIG", panelRect.x + panelRect.w / 2, y, ACCENT);
    y += rowH;

    struct Row {
        const char* label;
        const char* value;
    };

    const std::string sizeValue = std::format("< {} >", setup.size);
    const std::string goalValue = std::format("< {} >", setup.goal);
    const std::string modeValue = std::format("< {} >", modeToString(static_cast<int>(setup.mode)));
    const std::string endRuleValue = std::format("< {} >", endRuleToString(static_cast<int>(setup.endRule)));
    const Row displayRows[] = {
        {"SIZE", sizeValue.c_str()},
        {"GOAL", goalValue.c_str()},
        {"MODE", modeValue.c_str()},
        {"ENDRULE", endRuleValue.c_str()},
    };

    for (int i = 0; i < 4; ++i) {
        const Row& row = displayRows[i];
        SDL_Rect optionRect = {left, y, rowW, rowH};
        const bool selected = selectedField == i;
        SDL_SetRenderDrawColor(renderer, selected ? 48 : 30, selected ? 55 : 36, selected ? 72 : 49, 245);
        SDL_RenderFillRect(renderer, &optionRect);
        SDL_SetRenderDrawColor(renderer, ACCENT.r, ACCENT.g, ACCENT.b, selected ? 255 : 180);
        SDL_RenderDrawRect(renderer, &optionRect);

        renderText(row.label, optionRect.x + 24, optionRect.y + (rowH - 16) / 2, TEXT_PRIMARY);
        renderTextCentered(row.value, optionRect.x + rowW / 2, optionRect.y + (rowH - 16) / 2, TEXT_MUTED);
        y += rowH + gap;
    }

    SDL_Rect confirmRect = {
        left + rowW / 4,
        panelRect.y + panelRect.h - rowH * 2 -50,
        rowW / 2,
        rowH,
    };
    SDL_SetRenderDrawColor(renderer, 55, 69, 91, 250);
    SDL_RenderFillRect(renderer, &confirmRect);
    SDL_SetRenderDrawColor(renderer, ACCENT.r, ACCENT.g, ACCENT.b, ACCENT.a);
    SDL_RenderDrawRect(renderer, &confirmRect);
    renderTextCentered("CONFIRM", confirmRect.x + confirmRect.w / 2, confirmRect.y + (rowH - 16) / 2, TEXT_PRIMARY);

    renderPresent();
}

void SDLRenderer::showBotConfigScreen(const GameSetup& setup, int selectedField) {
    if (!renderer) {
        return;
    }

    if (game_bg) {
        SDL_Rect background = {0, 0, screenWidth, screenHeight};
        renderTexture(game_bg, background);
    } else {
        clearScreen();
    }

    const int panelWidth = std::min(screenWidth * 4 / 5, 720);
    const int panelHeight = std::min(screenHeight * 3 / 4, 560);
    SDL_Rect panelRect = {
        (screenWidth - panelWidth) / 2,
        (screenHeight - panelHeight) / 2,
        panelWidth,
        panelHeight,
    };

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, PANEL_DARK.r, PANEL_DARK.g, PANEL_DARK.b, PANEL_DARK.a);
    SDL_RenderFillRect(renderer, &panelRect);

    if (play_config_panel) {
        renderTexture(play_config_panel, panelRect);
    }

    const int rowW = panelRect.w * 2 / 3;
    const int left = panelRect.x + (panelRect.w - rowW) / 2;
    const int rowH = std::max(44, panelRect.h / 10);
    const int gap = std::max(12, panelRect.h / 24);
    int y = panelRect.y + panelRect.h / 7 + 40;
    const int botCount = setup.mode == GameMode::EVE ? 2 : 1;

    renderTextCentered("BOT CONFIG", panelRect.x + panelRect.w / 2, y, ACCENT);
    y += rowH;

    for (int i = 0; i < botCount; ++i) {
        const bool selected = selectedField == i;
        const int levelIndex = setup.mode == GameMode::PVE ? 1 : i;
        SDL_Rect optionRect = {left, y + i * (rowH + gap), rowW, rowH};

        SDL_SetRenderDrawColor(renderer, selected ? 48 : 30, selected ? 55 : 36, selected ? 72 : 49, 245);
        SDL_RenderFillRect(renderer, &optionRect);
        SDL_SetRenderDrawColor(renderer, ACCENT.r, ACCENT.g, ACCENT.b, selected ? 255 : 180);
        SDL_RenderDrawRect(renderer, &optionRect);

        renderText(std::format("BOT {}", i + 1), optionRect.x + 24, optionRect.y + (rowH - 16) / 2, TEXT_PRIMARY);
        renderTextCentered(
            std::format("< {} >", botToString(static_cast<int>(setup.levels[levelIndex]))),
            optionRect.x + rowW / 2,
            optionRect.y + (rowH - 16) / 2,
            TEXT_MUTED);
    }

    SDL_Rect confirmRect = {
        left + rowW / 4,
        panelRect.y + panelRect.h - rowH * 2 - 50,
        rowW / 2,
        rowH,
    };
    SDL_SetRenderDrawColor(renderer, 55, 69, 91, 250);
    SDL_RenderFillRect(renderer, &confirmRect);
    SDL_SetRenderDrawColor(renderer, ACCENT.r, ACCENT.g, ACCENT.b, ACCENT.a);
    SDL_RenderDrawRect(renderer, &confirmRect);
    renderTextCentered("CONFIRM", confirmRect.x + confirmRect.w / 2, confirmRect.y + (rowH - 16) / 2, TEXT_PRIMARY);

    setWindowMessage("Bot Config");
    renderPresent();
}

void SDLRenderer::renderButton(Button& button) {
    SDL_Texture* texture = button.normal;
    if (button.isPressed && button.pressed) {
        texture = button.pressed;
    } else if (button.isHovered && button.hover) {
        texture = button.hover;
    }

    renderTexture(texture, button.rect);
}

void SDLRenderer::updateButton(Button& button, int mouseX, int mouseY, bool mouseDown) {
    button.isHovered =
        mouseX >= button.rect.x &&
        mouseY >= button.rect.y &&
        mouseX < button.rect.x + button.rect.w &&
        mouseY < button.rect.y + button.rect.h;
    button.isPressed = button.isHovered && mouseDown;
}

void SDLRenderer::drawWinLine(const std::vector<std::pair<int, int>>& winCells) {
    if (!renderer || winCells.empty()) {
        return;
    }

    const auto& [firstRow, firstCol] = winCells.front();
    const auto& [lastRow, lastCol] = winCells.back();
    SDL_Rect firstCell = cellRect(firstRow, firstCol, lastBoardSize);
    SDL_Rect lastCell = cellRect(lastRow, lastCol, lastBoardSize);
    const int x1 = firstCell.x + firstCell.w / 2;
    const int y1 = firstCell.y + firstCell.h / 2;
    const int x2 = lastCell.x + lastCell.w / 2;
    const int y2 = lastCell.y + lastCell.h / 2;

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, WIN_LINE_COLOR.r, WIN_LINE_COLOR.g, WIN_LINE_COLOR.b, WIN_LINE_COLOR.a);

    constexpr int thickness = 5;
    constexpr int radius = thickness / 2;
    for (int offset = -radius; offset <= radius; ++offset) {
        SDL_RenderDrawLine(renderer, x1 + offset, y1, x2 + offset, y2);
        SDL_RenderDrawLine(renderer, x1, y1 + offset, x2, y2 + offset);
    }
}

void SDLRenderer::freeTextures() {
    SDL_Texture** textures[] = {
        &menu_bg,
        &game_bg,
        &title_tictactoe,
        &play_config_panel,
        &settings_panel,
        &cell_empty,
        &cell_hover,
        &cell_win,
        &piece_x,
        &piece_o,
        &button_large_normal,
        &button_large_hover,
        &button_large_pressed,
        &pause_panel,
        &result_panel,
        &x_win,
        &o_win,
        &draw,
    };

    for (SDL_Texture** texture : textures) {
        if (*texture) {
            SDL_DestroyTexture(*texture);
            *texture = nullptr;
        }
    }
}

void SDLRenderer::drawRect(int x, int y, int w, int h, SDL_Color color, bool filled) {
    if (!renderer) {
        return;
    }

    SDL_Rect rect = {x, y, w, h};
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);

    if (filled) {
        SDL_RenderFillRect(renderer, &rect);
    } else {
        SDL_RenderDrawRect(renderer, &rect);
    }
}

void SDLRenderer::drawLine(int x1, int y1, int x2, int y2, SDL_Color color, int thickness) {
    if (!renderer) {
        return;
    }

    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    const int radius = std::max(1, thickness / 2);
    for (int dx = -radius; dx <= radius; ++dx) {
        for (int dy = -radius; dy <= radius; ++dy) {
            SDL_RenderDrawLine(renderer, x1 + dx, y1 + dy, x2 + dx, y2 + dy);
        }
    }
}

void SDLRenderer::renderText(const std::string& text, int x, int y, SDL_Color color) {
    if (!renderer || !uiFont || text.empty()) {
        return;
    }

    SDL_Surface* surface = TTF_RenderUTF8_Blended(uiFont, text.c_str(), color);
    if (!surface) {
        return;
    }

    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_Rect dest = {x, y, surface->w, surface->h};
    SDL_FreeSurface(surface);

    if (!texture) {
        return;
    }

    SDL_RenderCopy(renderer, texture, nullptr, &dest);
    SDL_DestroyTexture(texture);
}

void SDLRenderer::renderTextCentered(const std::string& text, int centerX, int y, SDL_Color color) {
    if (!uiFont || text.empty()) {
        return;
    }

    int width = 0;
    int height = 0;
    if (TTF_SizeUTF8(uiFont, text.c_str(), &width, &height) != 0) {
        renderText(text, centerX, y, color);
        return;
    }

    renderText(text, centerX - width / 2, y, color);
}

SDL_Rect SDLRenderer::boardRect(int size) const {
    (void)size;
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

SDL_Rect SDLRenderer::cellRect(int row, int col, int size) const {
    SDL_Rect board = boardRect(size);
    const int cell = std::max(1, board.w / std::max(1, size));
    return {
        board.x + col * cell,
        board.y + row * cell,
        cell,
        cell,
    };
}

void SDLRenderer::setWindowMessage(const char* message) {
    if (window && message) {
        SDL_SetWindowTitle(window, message);
    }
}

void SDLRenderer::showSelectMenu(SelectType selectType, int context) {
    if (!renderer) {
        return;
    }

    if (selectType == SelectType::GAME_CONFIG_UI) {
        renderGameConfigScreen();
        setWindowMessage(selectTypeName(selectType));
        return;
    }

    if (selectType == SelectType::SETTINGS_UI) {
        showSettingsScreen(std::clamp(context == NO_CONTEXT ? 80 : context, 0, 100));
        return;
    }

    if (menu_bg) {
        SDL_Rect background = {0, 0, screenWidth, screenHeight};
        renderTexture(menu_bg, background);
    } else {
        clearScreen();
    }

    if (selectType == SelectType::TITLE_UI) {
        int texW = 0, texH = 0;
        SDL_QueryTexture(title_tictactoe, nullptr, nullptr, &texW, &texH);

        double scale = 0.5;

        int w = texW * scale;
        int h = texH * scale;

        int offsetY = 65;

        SDL_Rect dest = {
            screenWidth / 2 - w / 2,
            screenHeight / 4 - h / 2 + offsetY,
            w,
            h
        };

renderTexture(title_tictactoe, dest);   

        const int menuButtonWidth = std::clamp(screenWidth * 7 / 20, 220, 360);
        const int menuButtonHeight = std::clamp(screenHeight / 13, 46, 68);
        const int buttonX = (screenWidth - menuButtonWidth) / 2;
        const int spacing = std::max(14, menuButtonHeight / 3);
        const int totalHeight = menuButtonHeight * 3 + spacing * 2;
        const int firstButtonY = std::min(
            screenHeight - totalHeight - std::max(24, screenHeight / 16),
            std::max(screenHeight / 2 - menuButtonHeight / 2, screenHeight / 3));
        const char* labels[] = {"PLAY", "SETTINGS", "EXIT"};
        for (int i = 0; i < 3; ++i) {
            SDL_Rect buttonRect = {
                buttonX,
                firstButtonY + i * (menuButtonHeight + spacing),
                menuButtonWidth,
                menuButtonHeight,
            };
            SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
            SDL_SetRenderDrawColor(renderer, 20, 24, 35, 235);
            SDL_RenderFillRect(renderer, &buttonRect);
            SDL_SetRenderDrawColor(renderer, ACCENT.r, ACCENT.g, ACCENT.b, 220);
            SDL_RenderDrawRect(renderer, &buttonRect);
            renderTextCentered(
                labels[i],
                buttonRect.x + buttonRect.w / 2,
                buttonRect.y + (buttonRect.h - 16) / 2,
                TEXT_PRIMARY);
        }
    } else {
        SDL_Texture* panel = play_config_panel ? play_config_panel : settings_panel;
        renderCenteredTexture(
            panel,
            screenWidth / 2,
            screenHeight / 2,
            screenWidth * 9 / 10,
            screenHeight * 3 / 4);

        if (button_large_normal) {
            int buttonWidth = 0;
            int buttonHeight = 0;
            if (SDL_QueryTexture(button_large_normal, nullptr, nullptr, &buttonWidth, &buttonHeight) == 0) {
                const int buttonX = (screenWidth - buttonWidth) / 2;
                const int buttonY = screenHeight / 2 + buttonHeight / 2;
                SDL_Rect buttonRect = {
                    buttonX,
                    buttonY,
                    buttonWidth,
                    buttonHeight,
                };
                renderTexture(button_large_normal, buttonRect);
            }
        }
    }

    std::string message = selectTypeName(selectType);
    if (context != NO_CONTEXT) {
        message += std::format(" ({})", context);
    }
    setWindowMessage(message.c_str());
    renderPresent();
}

void SDLRenderer::renderSettingsPanel(int volume) {
    if (!renderer) {
        return;
    }

    SDL_Texture* panel = settings_panel ? settings_panel : play_config_panel;
    renderCenteredTexture(
        panel,
        screenWidth / 2,
        screenHeight / 2,
        screenWidth * 7 / 10,
        screenHeight * 2 / 3);

    const int panelCenterY = screenHeight / 2;
    renderTextCentered("SETTINGS", screenWidth / 2, panelCenterY - 130, ACCENT);
    renderTextCentered(std::format("VOLUME  < {} > ", std::clamp(volume, 0, 100)), screenWidth / 2, panelCenterY - 60, TEXT_PRIMARY);

    const int sliderW = std::clamp(screenWidth / 2, 280, 460);
    SDL_Rect slider = {(screenWidth - sliderW) / 2, panelCenterY + 10, sliderW, 12};
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, 30, 36, 49, 245);
    SDL_RenderFillRect(renderer, &slider);

    SDL_Rect fill = slider;
    fill.w = slider.w * std::clamp(volume, 0, 100) / 100;
    SDL_SetRenderDrawColor(renderer, ACCENT.r, ACCENT.g, ACCENT.b, 230);
    SDL_RenderFillRect(renderer, &fill);

    const int knobSize = 24;
    SDL_Rect knob = {
        slider.x + fill.w - knobSize / 2,
        slider.y + slider.h / 2 - knobSize / 2,
        knobSize,
        knobSize,
    };
    SDL_SetRenderDrawColor(renderer, 245, 247, 250, 255);
    SDL_RenderFillRect(renderer, &knob);

    const int buttonW = std::clamp(screenWidth / 4, 160, 240);
    const int buttonH = std::clamp(screenHeight / 14, 44, 60);
    SDL_Rect back = {(screenWidth - buttonW) / 2, screenHeight * 2 / 3 + 75, buttonW, buttonH};
    SDL_SetRenderDrawColor(renderer, 20, 24, 35, 235);
    SDL_RenderFillRect(renderer, &back);
    SDL_SetRenderDrawColor(renderer, ACCENT.r, ACCENT.g, ACCENT.b, 220);
    SDL_RenderDrawRect(renderer, &back);
    renderTextCentered("BACK", back.x + back.w / 2, back.y + (back.h - 16) / 2, TEXT_PRIMARY);
}

void SDLRenderer::showSettingsScreen(int volume) {
    if (!renderer) {
        return;
    }

    if (menu_bg) {
        SDL_Rect background = {0, 0, screenWidth, screenHeight};
        renderTexture(menu_bg, background);
    } else {
        clearScreen();
    }

    renderSettingsPanel(volume);

    setWindowMessage("Settings");
    renderPresent();
}

void SDLRenderer::showSettingsScreen(int volume, const char board[][BOARD_N_MAX], const int size) {
    if (!renderer) {
        return;
    }

    renderBoardScene(board, size, false);
    renderOverlay(175);
    renderSettingsPanel(volume);

    setWindowMessage("Settings");
    renderPresent();
}

void SDLRenderer::showPauseMenuScreen() {
    if (!renderer) {
        return;
    }

    renderOverlay(175);
    renderTextCentered("PAUSE", screenWidth / 2, screenHeight / 4, ACCENT);

    const int buttonW = std::clamp(screenWidth * 2 / 5, 220, 360);
    const int buttonH = std::clamp(screenHeight / 13, 46, 68);
    const int spacing = std::max(14, buttonH / 3);
    const int totalH = buttonH * 3 + spacing * 2;
    const int firstY = (screenHeight - totalH) / 2;
    const char* labels[] = {"RESUME", "SETTINGS", "EXIT"};

    for (int i = 0; i < 3; ++i) {
        SDL_Rect rect = {(screenWidth - buttonW) / 2, firstY + i * (buttonH + spacing), buttonW, buttonH};
        SDL_SetRenderDrawColor(renderer, 20, 24, 35, 240);
        SDL_RenderFillRect(renderer, &rect);
        SDL_SetRenderDrawColor(renderer, ACCENT.r, ACCENT.g, ACCENT.b, 220);
        SDL_RenderDrawRect(renderer, &rect);
        renderTextCentered(labels[i], rect.x + rect.w / 2, rect.y + (rect.h - 16) / 2, TEXT_PRIMARY);
    }

    setWindowMessage("Pause");
    renderPresent();
}

void SDLRenderer::showPauseMenuScreen(const char board[][BOARD_N_MAX], const int size) {
    if (!renderer) {
        return;
    }

    renderBoardScene(board, size, false);
    showPauseMenuScreen();
}

void SDLRenderer::setAudioVolume(int volume) {
    audio.setVolume(volume);
}

void SDLRenderer::showInvalidSelect(SelectType selectType, int context) {
    std::string message = std::format("Invalid {}: {}", selectTypeName(selectType), context);
    setWindowMessage(message.c_str());
    renderPresent();
}

void SDLRenderer::showValidSelect(SelectType selectType, int context) {
    std::string value;
    if (selectType == SelectType::GAME_MODE_UI) {
        value = modeToString(context);
    } else if (selectType == SelectType::BOT_LEVEL_UI || selectType == SelectType::MUL_BOT_LEVEL_UI) {
        value = botToString(context);
    } else {
        value = std::to_string(context);
    }

    std::string message = std::format("Selected {}: {}", selectTypeName(selectType), value);
    setWindowMessage(message.c_str());
    renderPresent();
}

void SDLRenderer::renderBoardScene(const char board[][BOARD_N_MAX], const int size, bool drawPauseButton) {
    if (!renderer) {
        return;
    }

    lastBoardSize = std::max(BOARD_N_MIN, std::min(size, BOARD_N_MAX));
    if (game_bg) {
        SDL_Rect background = {0, 0, screenWidth, screenHeight};
        renderTexture(game_bg, background);
    } else {
        clearScreen();
    }

    SDL_Rect bounds = boardRect(lastBoardSize);
    const int cell = std::max(1, bounds.w / lastBoardSize);
    int mouseX = 0;
    int mouseY = 0;
    SDL_GetMouseState(&mouseX, &mouseY);
    const bool mouseOnBoard =
        mouseX >= bounds.x &&
        mouseY >= bounds.y &&
        mouseX < bounds.x + cell * lastBoardSize &&
        mouseY < bounds.y + cell * lastBoardSize;
    const int hoverCol = mouseOnBoard ? (mouseX - bounds.x) / cell : -1;
    const int hoverRow = mouseOnBoard ? (mouseY - bounds.y) / cell : -1;

    for (int row = 0; row < lastBoardSize; ++row) {
        for (int col = 0; col < lastBoardSize; ++col) {
            SDL_Rect cellBounds = cellRect(row, col, lastBoardSize);
            cellBounds.w = cell;
            cellBounds.h = cell;
            SDL_Texture* cellTexture = (row == hoverRow && col == hoverCol) ? cell_hover : cell_empty;
            renderTexture(cellTexture, cellBounds);

            if (board[row][col] == 'X') {
                const int pieceSize = std::max(1, cellBounds.w * 3 / 4);
                SDL_Rect pieceRect = {
                    cellBounds.x + (cellBounds.w - pieceSize) / 2,
                    cellBounds.y + (cellBounds.h - pieceSize) / 2,
                    pieceSize,
                    pieceSize,
                };
                renderTexture(piece_x, pieceRect);
            } else if (board[row][col] == 'O') {
                const int pieceSize = std::max(1, cellBounds.w * 3 / 4);
                SDL_Rect pieceRect = {
                    cellBounds.x + (cellBounds.w - pieceSize) / 2,
                    cellBounds.y + (cellBounds.h - pieceSize) / 2,
                    pieceSize,
                    pieceSize,
                };
                renderTexture(piece_o, pieceRect);
            }
        }
    }

    if (drawPauseButton) {
        const int pauseSize = std::clamp(screenWidth / 18, 34, 48);
        const int pauseMargin = std::max(16, screenWidth / 40);
        SDL_Rect pauseRect = {screenWidth - pauseSize - pauseMargin, pauseMargin, pauseSize, pauseSize};
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(renderer, 20, 24, 35, 220);
        SDL_RenderFillRect(renderer, &pauseRect);
        SDL_SetRenderDrawColor(renderer, ACCENT.r, ACCENT.g, ACCENT.b, 220);
        SDL_RenderDrawRect(renderer, &pauseRect);
        if (pause_panel) {
            // keep pause_panel loaded; icon asset is not currently stored as a texture.
        }
        const int barW = std::max(4, pauseRect.w / 6);
        const int barH = pauseRect.h * 3 / 5;
        const int barY = pauseRect.y + (pauseRect.h - barH) / 2;
        SDL_Rect leftBar = {pauseRect.x + pauseRect.w / 3 - barW, barY, barW, barH};
        SDL_Rect rightBar = {pauseRect.x + pauseRect.w * 2 / 3, barY, barW, barH};
        SDL_SetRenderDrawColor(renderer, TEXT_PRIMARY.r, TEXT_PRIMARY.g, TEXT_PRIMARY.b, TEXT_PRIMARY.a);
        SDL_RenderFillRect(renderer, &leftBar);
        SDL_RenderFillRect(renderer, &rightBar);
    }
}

void SDLRenderer::displayBoard(const char board[][BOARD_N_MAX], const int size) {
    renderBoardScene(board, size, true);

    renderPresent();
}

void SDLRenderer::showMove(const int row, const int col) {
    SDL_Rect cell = cellRect(row, col, lastBoardSize);
    drawRect(cell.x + 2, cell.y + 2, cell.w - 4, cell.h - 4, HIGHLIGHT, true);

    std::string message = std::format("Move played at ({}, {})", row, col);
    setWindowMessage(message.c_str());
    renderPresent();
}

void SDLRenderer::showInvalidMove() {
    setWindowMessage("Invalid move");
    renderPresent();
}

void SDLRenderer::showPlayer(const int player, const bool is_bot) {
    std::string message = std::format(
        "Player {} ({}){}'s turn",
        player + 1,
        player == 0 ? "X" : "O",
        is_bot ? " [Bot]" : "");
    setWindowMessage(message.c_str());
    renderPresent();
}

void SDLRenderer::showResult(const int winner, const bool is_bot, const WinLine* winLine) {
    if (winLine) {
        drawWinLine(winLine->cells);
    }

    renderResultScreen(winner);

    std::string message;
    if (winner == DRAW_RESULT) {
        message = "Game result: draw";
    } else {
        message = std::format("Player {}{} wins!", winner + 1, is_bot ? " [Bot]" : "");
    }
    setWindowMessage(message.c_str());
    renderPresent();
}

void SDLRenderer::printResult(const GameResult& gameResult) {
    std::cout << gameResult.winner << ' ' << gameResult.turns << '\n';
}

void SDLRenderer::close() {
    audio.close();
    freeTextures();

    if (uiFont) {
        TTF_CloseFont(uiFont);
        uiFont = nullptr;
    }

    if (renderer) {
        SDL_DestroyRenderer(renderer);
        renderer = nullptr;
    }

    if (window) {
        SDL_DestroyWindow(window);
        window = nullptr;
    }

    if (TTF_WasInit()) {
        TTF_Quit();
    }

    freeImageLibrary();
    SDL_Quit();
}
