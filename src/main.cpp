#include "Chip8.hpp"
#include "Platform.hpp"
#include <SDL2/SDL.h>
#include <iostream>
#include <chrono>
#include <thread>

int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        std::cerr << "Invalid number of arguments. Usage: chip-8-emulator <PROGRAM_PATH>" << std::endl;
        return -1;
    }

    const int WINDOW_SCALING_FACTOR = 10;

    int windowWidth = Chip8::DISPLAY_WIDTH * WINDOW_SCALING_FACTOR;
    int windowHeight = Chip8::DISPLAY_HEIGHT * WINDOW_SCALING_FACTOR;

    Platform platform("CHIP-8 Emulator", windowWidth, windowHeight, Chip8::DISPLAY_WIDTH, Chip8::DISPLAY_HEIGHT);

    Chip8 chip8;

    bool isLoaded = chip8.loadProgram(argv[1]);

    if (!isLoaded)
    {
        std::cerr << "Could not load the program." << std::endl;
        return -1;
    }

    uint32_t pixels[Chip8::DISPLAY_WIDTH * Chip8::DISPLAY_HEIGHT];
    int pitch = sizeof(pixels[0]) * Chip8::DISPLAY_WIDTH;

    bool quit = false;

    const uint32_t FRAME_RATE = 60;
    const uint32_t TARGET_FRAME_TIME = 1000 / FRAME_RATE;
    const uint32_t CYCLES_PER_FRAME = 12;

    uint32_t frameCount = 0;
    uint32_t fpsTimer = SDL_GetTicks();

    while (!quit)
    {   
        uint32_t frameStart = SDL_GetTicks();

        quit = platform.processInput(chip8.keypad);
        
        for (int i = 0; i < CYCLES_PER_FRAME; i++)
        {
            chip8.cycle();
        }
        
        for (int i = 0; i < Chip8::DISPLAY_WIDTH * Chip8::DISPLAY_HEIGHT; i++)
        {
            if (chip8.display[i] != 0)
            {
                pixels[i] = 0xFFFFFFFF;
            }
            else
            {
                pixels[i] = 0x000000FF;
            }
        }

        chip8.decrementTimers();

        platform.beep(chip8.getSoundTimer() > 0);

        platform.update(pixels, pitch);

        uint32_t frameTime = SDL_GetTicks() - frameStart;

        if (frameTime < TARGET_FRAME_TIME)
        {
            SDL_Delay(TARGET_FRAME_TIME - frameTime);
        }

        frameCount++;

        if (SDL_GetTicks() - fpsTimer >= 1000)
        {
            frameCount = 0;
            fpsTimer = SDL_GetTicks();
        }
    }

    return 0;
}