#pragma once

#include <SDL2/SDL.h>
#include <cstdint>
#include <string>

class Platform
{
private:
    SDL_Window* window;
    SDL_Renderer* renderer;
    SDL_Texture* texture;
    SDL_AudioDeviceID audioDevice;

public:
    Platform(const char* title, int windowWidth, int windowHeight, int textureWidth, int textureHeight);
    ~Platform();

    void update(const void* buffer, int pitch);
    bool processInput(uint8_t* keys);
    static void audioCallback(void* userdata, uint8_t* stream, int len);
    void beep(bool play);
};