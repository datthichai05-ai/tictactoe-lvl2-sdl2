/**
 * SDL Renderer header file
 */

#pragma once

/* ---------- Importing ---------- */

#include <string>
#include <utility>
#include <vector>

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>

#include "../game/interface/i_renderer.h"
#include "../game/logic.h"
#include "audio.h"

/* ---------- Declarations ---------- */

class SDLRenderer : public I_Renderer {
   private:
    struct Button {
        SDL_Rect rect;
        SDL_Texture* normal;
        SDL_Texture* hover;
        SDL_Texture* pressed;
        bool isHovered;
        bool isPressed;
    };

    enum class PauseMenuAction {
        None,
        Resume,
        Settings,
        Exit,
    };

    enum class ResultMenuAction {
        None,
        Replay,
        BackToMenu,
    };

    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    void* imageLibrary = nullptr;
    SDL_Texture* menu_bg = nullptr;
    SDL_Texture* game_bg = nullptr;
    SDL_Texture* title_tictactoe = nullptr;
    SDL_Texture* play_config_panel = nullptr;
    SDL_Texture* settings_panel = nullptr;
    SDL_Texture* cell_empty = nullptr;
    SDL_Texture* cell_hover = nullptr;
    SDL_Texture* cell_win = nullptr;
    SDL_Texture* piece_x = nullptr;
    SDL_Texture* piece_o = nullptr;
    SDL_Texture* button_large_normal = nullptr;
    SDL_Texture* button_large_hover = nullptr;
    SDL_Texture* button_large_pressed = nullptr;
    SDL_Texture* pause_panel = nullptr;
    SDL_Texture* result_panel = nullptr;
    SDL_Texture* x_win = nullptr;
    SDL_Texture* o_win = nullptr;
    SDL_Texture* draw = nullptr;
    SDLAudio audio;
    TTF_Font* uiFont = nullptr;
    int screenWidth = 800;
    int screenHeight = 800;
    int boardPadding = 100;
    int lastBoardSize = BOARD_N_MIN;
    Button resumeButton = {};
    Button settingsButton = {};
    Button exitButton = {};
    Button replayButton = {};
    Button backToMenuButton = {};
    bool pauseMouseWasDown = false;
    bool resultMouseWasDown = false;
    PauseMenuAction pauseMenuAction = PauseMenuAction::None;
    ResultMenuAction resultMenuAction = ResultMenuAction::None;

    using ImgLoadFn = SDL_Surface* (*)(const char*);
    using ImgInitFn = int (*)(int);
    using ImgQuitFn = void (*)();
    using ImgGetErrorFn = const char* (*)();

    ImgLoadFn imgLoad = nullptr;
    ImgInitFn imgInit = nullptr;
    ImgQuitFn imgQuit = nullptr;
    ImgGetErrorFn imgGetError = nullptr;

    bool loadImageLibrary();
    void freeImageLibrary();
    SDL_Texture* loadTexture(const std::string& path);
    void renderTexture(SDL_Texture* texture, const SDL_Rect& dest);
    void renderCenteredTexture(SDL_Texture* texture, int centerX, int centerY, int maxWidth = 0, int maxHeight = 0);
    void renderOverlay(int alpha = 140);
    void renderSettingsPanel(int volume);
    void renderPauseScreen();
    void renderResultScreen(int winner);
    void renderGameConfigScreen();
    void renderButton(Button& button);
    void updateButton(Button& button, int mouseX, int mouseY, bool mouseDown);
    void drawWinLine(const std::vector<std::pair<int, int>>& winCells);
    void freeTextures();
    void renderPresent();
    void drawRect(int x, int y, int w, int h, SDL_Color color, bool filled);
    void drawLine(int x1, int y1, int x2, int y2, SDL_Color color, int thickness = 1);
    void renderText(const std::string& text, int x, int y, SDL_Color color);
    void renderTextCentered(const std::string& text, int centerX, int y, SDL_Color color);
    void renderBoardScene(const char board[][BOARD_N_MAX], const int size, bool drawPauseButton);
    SDL_Rect boardRect(int size) const;
    SDL_Rect cellRect(int row, int col, int size) const;
    void setWindowMessage(const char* message);

   public:
    SDLRenderer();
    ~SDLRenderer();

    void init(const RunConfig& config) override;
    void clearScreen() override;
    void showSelectMenu(SelectType selectType, int context = NO_CONTEXT) override;
    void showInvalidSelect(SelectType selectType, int context = NO_CONTEXT) override;
    void showValidSelect(SelectType selectType, int context = NO_CONTEXT) override;
    void displayBoard(const char board[][BOARD_N_MAX], const int size) override;
    void showMove(const int row, const int col) override;
    void showInvalidMove() override;
    void showPlayer(const int player, const bool is_bot) override;
    void showResult(const int winner, const bool is_bot, const WinLine* winLine = nullptr) override;
    void printResult(const GameResult& gameResult) override;
    void showGameConfigScreen(const GameSetup& setup, int selectedField);
    void showBotConfigScreen(const GameSetup& setup, int selectedField);
    void showSettingsScreen(int volume);
    void showSettingsScreen(int volume, const char board[][BOARD_N_MAX], const int size);
    void showPauseMenuScreen();
    void showPauseMenuScreen(const char board[][BOARD_N_MAX], const int size);
    void showResultScreen(const GameResult& gameResult);
    void setAudioVolume(int volume);
    void close() override;
};
