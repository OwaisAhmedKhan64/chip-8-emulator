#include "Chip8.hpp"
#include <fstream>

Chip8::Chip8()
{
    initialize();
}

void Chip8::initialize()
{
    pc = 0x200;
    I = 0x000;
    sp = 0x0;
    delayTimer = 0x00;
    soundTimer = 0x00;

    for (int i = 0; i < 4096; i++)
    {
        memory[i] = 0x00;
    }

    const unsigned int FONTSET_SIZE = 80;

    uint8_t fontset[FONTSET_SIZE] =
    {
        0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
        0x20, 0x60, 0x20, 0x20, 0x70, // 1
        0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
        0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
        0x90, 0x90, 0xF0, 0x10, 0x10, // 4
        0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
        0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
        0xF0, 0x10, 0x20, 0x40, 0x40, // 7
        0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
        0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
        0xF0, 0x90, 0xF0, 0x90, 0x90, // A
        0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
        0xF0, 0x80, 0x80, 0x80, 0xF0, // C
        0xE0, 0x90, 0x90, 0x90, 0xE0, // D
        0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
        0xF0, 0x80, 0xF0, 0x80, 0x80  // F
    };

    const uint8_t FONTSET_START_ADDRESS = 0x50;

    for (int i = 0; i < FONTSET_SIZE; i++)
    {
        memory[FONTSET_START_ADDRESS + i] = fontset[i];
    }

    for (int i = 0; i < 16; i++)
    {
        V[i] = 0x00;
    }

    for (int i = 0; i < 16; i++)
    {
        stack[i] = 0x0000;
    }

    for (int i = 0; i < 64 * 32; i++)
    {
        display[i] = 0x00;
    }

    for (int i = 0; i < 16; i++)
    {
        keypad[i] = 0x00;
    }
}

bool Chip8::loadProgram(const std::string& filename)
{
    std::ifstream file(filename, std::ios::binary | std::ios::ate);
    
    if (!file.is_open())
    {
        return false;
    }
    
    std::streampos size = file.tellg();
    const std::size_t MAX_SIZE = sizeof(memory) - 0x0200;

    if (size > MAX_SIZE)
    {
        file.close();
        return false;
    }

    file.seekg(0, std::ios::beg);
    file.read(reinterpret_cast<char*>(&memory[0x0200]), size);
    file.close();

    return true;
}