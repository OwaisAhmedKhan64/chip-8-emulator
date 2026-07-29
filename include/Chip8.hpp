#pragma once

#include <cstdint>
#include <string>

class Chip8
{
private:
    uint8_t memory[4096];       // Random Access Memory
    uint8_t V[16];              // Registers
    uint16_t I;                 // Index Register
    uint16_t pc;                // Program Counter
    uint16_t stack[16];         // Call Stack
    uint8_t sp;                 // Stack Pointer
    uint8_t delayTimer;         // Delay Timer
    uint8_t soundTimer;         // Sound Timer
    

public:
    uint8_t display[64 * 32];   // Display Pixels
    uint8_t keypad[16];         // Keypad
    
    Chip8();
    void initialize();
    bool loadProgram(const std::string& filename);
    void cycle();
};