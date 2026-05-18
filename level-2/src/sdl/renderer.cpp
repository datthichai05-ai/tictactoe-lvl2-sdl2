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

const char* selectTypeName(SelectType selectType) {
    switch (selectType) {
        case SelectType::TITLE_UI:
            return "Tic Tac Toe";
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

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    if (loadImageLibrary()) {
        menu_bg = loadTexture("assets/images/ui/background/menu_bg.png");
        game_bg = loadTexture("assets/images/ui/background/game_bg.png");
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
    std::string message = selectTypeName(selectType);
    if (context != NO_CONTEXT) {
        message += std::format(" ({})", context);
    }
    setWindowMessage(message.c_str());
    renderPresent();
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

void SDLRenderer::displayBoard(const char board[][BOARD_N_MAX], const int size) {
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
    freeTextures();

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
