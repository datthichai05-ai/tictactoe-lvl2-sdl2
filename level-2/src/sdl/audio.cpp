/**
 * SDL audio backend implementation.
 */

#include "audio.h"

#include <algorithm>
#include <iostream>

SDLAudio::~SDLAudio() {
    close();
}

bool SDLAudio::init(const std::string& musicPath) {
    if (initialized) {
        return true;
    }

    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        std::cerr << "Mix_OpenAudio failed: " << Mix_GetError() << '\n';
        return false;
    }

    music = Mix_LoadMUS(musicPath.c_str());
    if (!music) {
        std::cerr << "Mix_LoadMUS failed for " << musicPath << ": " << Mix_GetError() << '\n';
        Mix_CloseAudio();
        return false;
    }

    initialized = true;
    return true;
}

void SDLAudio::playLoop() {
    if (music && Mix_PlayingMusic() == 0) {
        Mix_PlayMusic(music, -1);
    }
}

void SDLAudio::setVolume(int volume) {
    const int clamped = std::clamp(volume, 0, 100);
    Mix_VolumeMusic(clamped * MIX_MAX_VOLUME / 100);
}

void SDLAudio::close() {
    if (music) {
        Mix_HaltMusic();
        Mix_FreeMusic(music);
        music = nullptr;
    }

    if (initialized) {
        Mix_CloseAudio();
        initialized = false;
    }
}
