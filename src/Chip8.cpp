#include "Chip8.hpp"
#include <fstream>

Chip8::Chip8()
{
    initialize();
}

void Chip8::initialize()
{
    pc = START_ADDRESS;
    I = 0x000;
    sp = 0x0;
    delayTimer = 0x00;
    soundTimer = 0x00;

    for (int i = 0; i < MEMORY_SIZE; i++)
    {
        memory[i] = 0x00;
    }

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

    for (int i = 0; i < FONTSET_SIZE; i++)
    {
        memory[FONTSET_START_ADDRESS + i] = fontset[i];
    }

    for (int i = 0; i < REGISTER_COUNT; i++)
    {
        V[i] = 0x00;
    }

    for (int i = 0; i < STACK_SIZE; i++)
    {
        stack[i] = 0x0000;
    }

    for (int i = 0; i < DISPLAY_WIDTH * DISPLAY_HEIGHT; i++)
    {
        display[i] = 0x00;
    }

    for (int i = 0; i < KEYPAD_SIZE; i++)
    {
        keypad[i] = 0x00;
    }

    std::random_device rd;
    randomEngine.seed(rd());
    randomByte = std::uniform_int_distribution<uint8_t>(0, 255);
}

bool Chip8::loadProgram(const std::string& filename)
{
    std::ifstream file(filename, std::ios::binary | std::ios::ate);
    
    if (!file.is_open())
    {
        return false;
    }
    
    std::streampos size = file.tellg();
    const std::size_t MAX_SIZE = MEMORY_SIZE - START_ADDRESS;

    if (size <= 0 || size > MAX_SIZE)
    {
        file.close();
        return false;
    }

    file.seekg(0, std::ios::beg);
    file.read(reinterpret_cast<char*>(&memory[START_ADDRESS]), size);
    
    if (!file)
    {
        return false;
    }

    return true;
}