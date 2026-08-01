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

    while (!quit)
    {   
        quit = platform.processInput(chip8.keypad);
        
        for (int i = 0; i < 12; i++)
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

        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }

    return 0;
}