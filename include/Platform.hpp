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

public:
    Platform(const char* title, int windowWidth, int windowHeight, int textureWidth, int textureHeight);
    ~Platform();

    void update(const void* buffer, int pitch);
    bool processInput(uint8_t* keys);
};