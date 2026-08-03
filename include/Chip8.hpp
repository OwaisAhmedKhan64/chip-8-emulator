#pragma once

#include <cstdint>
#include <string>
#include <random>

class Chip8
{
public:
    static constexpr int MEMORY_SIZE = 4096;
    static constexpr int REGISTER_COUNT = 16;
    static constexpr int STACK_SIZE = 16;
    static constexpr int DISPLAY_WIDTH = 64;
    static constexpr int DISPLAY_HEIGHT = 32;
    static constexpr int KEYPAD_SIZE = 16;
    static constexpr int FONTSET_SIZE = 80;
    static constexpr uint8_t FONTSET_START_ADDRESS = 0x50;
    static constexpr uint16_t START_ADDRESS = 0x200;

private:
    uint8_t memory[MEMORY_SIZE];       // Random Access Memory
    uint8_t V[REGISTER_COUNT];              // Registers
    uint16_t I;                 // Index Register
    uint16_t pc;                // Program Counter
    uint16_t stack[STACK_SIZE];         // Call Stack
    uint8_t sp;                 // Stack Pointer
    uint8_t delayTimer;         // Delay Timer
    uint8_t soundTimer;         // Sound Timer
    bool hasDrawnThisFrame;
    int8_t keyPressed;

    std::default_random_engine randomEngine;
    std::uniform_int_distribution<uint8_t> randomByte;
    
public:
    uint8_t display[DISPLAY_WIDTH * DISPLAY_HEIGHT];   // Display Pixels
    uint8_t keypad[KEYPAD_SIZE];         // Keypad

    Chip8();
    void initialize();
    bool loadProgram(const std::string& filename);
    void cycle();
    void decrementTimers();

    uint8_t getSoundTimer() const;
};