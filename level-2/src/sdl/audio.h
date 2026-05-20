/**
 * SDL audio backend.
 */

#pragma once

#include <string>

#include <SDL2/SDL_mixer.h>

class SDLAudio {
   private:
    Mix_Music* music = nullptr;
    bool initialized = false;

   public:
    SDLAudio() = default;
    ~SDLAudio();

    bool init(const std::string& musicPath);
    void playLoop();
    void setVolume(int volume);
    void close();
};
